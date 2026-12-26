#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <commctrl.h>
#define ITEM_LENGTH_MAX 32
#define ITEM_COUNT_MAX 1024

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
int GetItems(HWND hwnd, char (*items)[32], int *count); 


int g_TextSize = 24;
HWND hBtn;
HWND hTrackBar;

LPCSTR g_text = "点击按钮抽取";

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR pCmdLine, int nCmdShow)
{
	time_t t;
	srand((unsigned)time(&t));
    // 注册窗口类 
    const char CLASS_NAME[]  = "EasyPick";
    
    WNDCLASS wc = { };

    wc.lpfnWndProc   = WindowProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    // 创建窗口

    HWND hwnd = CreateWindowExA(
        0,                              // 窗口扩展样式
        CLASS_NAME,                     // 窗口类 
        "抽取器",    // 窗口文字 
        WS_OVERLAPPEDWINDOW,            // 窗口样式

        // 窗口位置大小 
        CW_USEDEFAULT, CW_USEDEFAULT, 300, 350,

        NULL,       // 子窗口    
        NULL,       // 菜单
        hInstance,  // 实例句柄
        NULL        // Additional application data
        );
        
    hBtn = CreateWindowA(
    	"BUTTON",  // Predefined class; Unicode assumed 
    	"开始抽取",      // Button text 
    	WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,  // Styles 
    	10,         // x position 
    	10,         // y position 
    	100,        // Button width
    	50,        // Button height
    	hwnd,     // Parent window
    	NULL,       // No menu.
    	(HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE), 
    	NULL);      // Pointer not needed.
    /*
    hTrackBar = CreateWindowA(
		TRACKBAR_CLASSA,
		"",
		WS_CHILD | WS_VISIBLE | TBS_HORZ | TBS_BOTH,
		0,0,100,30,
		hwnd,
		NULL,
		hInstance,
		NULL);
	
	SendMessageW(hTrackBar, TBM_SETRANGEMIN, TRUE, 0);
	SendMessageW(hTrackBar, TBM_SETRANGEMAX, TRUE, 10); */

    if (hwnd == NULL)
    {
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);

    // Run the message loop.

    MSG msg = { };
    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            // All painting occurs here, between BeginPaint and EndPaint.

            FillRect(hdc, &ps.rcPaint, (HBRUSH) (COLOR_WINDOW+1));
            
            
            int nHeight = -MulDiv(g_TextSize, GetDeviceCaps(hdc, LOGPIXELSY), 72);
            
            HFONT hFont = CreateFontA(
				nHeight, 0, 0, 0,
				FW_NORMAL, FALSE, FALSE, FALSE,
				GB2312_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
				DEFAULT_PITCH | FF_SWISS, "SimSun"
				);
			HFONT hFontOriginal = (HFONT)SelectObject(hdc, hFont); // 选择hFont；返回值hFontOriginal是所替换对象的句柄
			//SetTextAlign(hdc, TA_LEFT|TA_TOP);

    		RECT rcClient;
    		GetClientRect(hwnd, &rcClient);
    		DrawTextA(
				hdc, "随机抽取器", -1, &rcClient,
            	DT_CENTER | DT_TOP | DT_SINGLELINE);
            
            rcClient.top = rcClient.top + 125;
            DrawTextA(
				hdc, g_text, -1, &rcClient,
            	DT_CENTER | DT_TOP | DT_SINGLELINE);
            	
            
            SelectObject(hdc, hFontOriginal);
            DeleteObject(hFont);

            EndPaint(hwnd, &ps);
        }
        return 0;
    
    case WM_SIZE:
    	{
		    UINT width = LOWORD(lParam);
			RECT rc = {};
			GetClientRect(hBtn,&rc);
		    int x = (int)(width - (rc.right - rc.left)) / 2;
		    MoveWindow(hBtn, x, 50, rc.right - rc.left, rc.bottom - rc.top, 1);
			    
		
    		InvalidateRect(hwnd, NULL, TRUE);
    		UpdateWindow(hwnd);
    	}
    	return 0;
    
    case WM_COMMAND:
    	{
    		if(HIWORD(wParam) == BN_CLICKED)
			{
	    		char items[ITEM_COUNT_MAX][ITEM_LENGTH_MAX];
				int count = 0;
				
	    		int getitems = GetItems(hwnd, &items[0], &count);
	    		if(getitems){return 0;}
	    		if(count == 0){MessageBoxA(hwnd,"请在程序目录下的item.txt文件里面写入抽取的条目。",NULL,MB_OK);}
	    		int n = rand() % (count+1); 
	    		g_text = items[n];
	    		InvalidateRect(hwnd, NULL, TRUE);
	    		UpdateWindow(hwnd);

    		}
		}
		return 0;
		

    }
    return DefWindowProcA(hwnd, uMsg, wParam, lParam);
}


/* Get Items for pick.
 * return:
 * 0 run normally
 * 1 items file open failed but created one success 
 * 2 items file open failed and failed to create
 *
 *  count start from 0, if file end with no enter, real lines is (count+2), and the array max is items[(count+2)-1], so the random number is (count+1)
 */ 
int GetItems(HWND hwnd, char (*items)[32], int *count){
	FILE *file = fopen("items.txt", "r");
	if(!file){

		FILE *createFile = fopen("items.txt", "w");
		if(!createFile){
			MessageBoxA(hwnd,"请在程序目录下新建一个item.txt文件，并写入抽取的条目。",NULL,MB_OK);
			return 2;
		}
		
		fclose(createFile);
		MessageBoxA(hwnd,"请在程序目录下的item.txt文件里面写入抽取的条目。",NULL,MB_OK);
		return 1;
	}
	int lines = 0;
	int columns = 0;
	for(;;){

	        int buf;
		buf = fgetc(file);
		if(buf == EOF && columns == 0){ // 当最后一行是空行时，line--避免随机数产生的下标对应的数组未初始化导致打印乱码 
			lines--;
			break;
		}
		else if(buf == EOF){
			break;
		}
		else if(buf == '\n' && columns == 0){ // 避免空行 
			continue;
		}
		else if(buf == '\n' || columns >= ITEM_LENGTH_MAX - 1 || lines >= ITEM_COUNT_MAX){
			items[lines][columns] = '\0';
			lines++;
			columns = 0;
			continue;
		}
		else{
			items[lines][columns] = (char)buf;
			columns++;
		}
	}
	fclose(file);
	*count = lines;
	return 0;
}
