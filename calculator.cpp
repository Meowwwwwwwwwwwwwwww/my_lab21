#include <windows.h>
#include <stdio.h>

#define ID_TEXT1    101
#define ID_EDIT1    102
#define ID_EDIT2    103
#define ID_ADD      104
#define ID_SUB      105
#define ID_MUL      106
#define ID_DIV      107

HWND edit1, edit2;

LRESULT CALLBACK WndProc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam) {
    char buffer1[100], buffer2[100], resultText[100];
    double x, y, result;

    switch(Message) {

         case WM_COMMAND:
            switch(LOWORD(wParam)) {

                case ID_ADD:
                case ID_SUB:
                case ID_MUL:
                case ID_DIV:

                    GetWindowText(edit1, buffer1, 100);
                    GetWindowText(edit2, buffer2, 100);

                    x = atof(buffer1);
                    y = atof(buffer2);

                    switch(LOWORD(wParam)) {
                        case ID_ADD: result = x + y; break;
                        case ID_SUB: result = x - y; break;
                        case ID_MUL: result = x * y; break;
                        case ID_DIV:
                            if (y == 0) {
                                MessageBox(hwnd, "Cannot divide by zero!", "Error", MB_OK);
                                return 0;
                            }
                            result = x / y;
                            break;
                    }

                    sprintf(resultText, "%f", result);
                    MessageBox(hwnd, resultText, "Result", MB_OK);
                    return 0;
            }
            break;

        case WM_DESTROY:
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd, Message, wParam, lParam);
    }
    return 0;
}



int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSEX wc;
    HWND hwnd;
    MSG msg;

    memset(&wc,0,sizeof(wc));
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    wc.hbrBackground = CreateSolidBrush(RGB(255, 0, 150)); // สีพื้นหลังสด
    wc.lpszClassName = "WindowClass";
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

    if(!RegisterClassEx(&wc)) {
        MessageBox(NULL, "Window Registration Failed!","Error!",MB_ICONEXCLAMATION|MB_OK);
        return 0;
    }

    hwnd = CreateWindowEx(0,"WindowClass","My Calculator",
        WS_VISIBLE | WS_SYSMENU,
        100, 100, 250, 200,
        NULL,NULL,hInstance,NULL);

    if(hwnd == NULL) {
        MessageBox(NULL, "Window Creation Failed!","Error!",MB_ICONEXCLAMATION|MB_OK);
        return 0;
    }

    CreateWindow("STATIC","Please input two numbers",
                 WS_VISIBLE | WS_CHILD | SS_CENTER,
                 20,10,200,20, hwnd,(HMENU)ID_TEXT1,NULL,NULL);

    edit1 = CreateWindow("EDIT","",WS_VISIBLE | WS_CHILD | WS_BORDER,
                 20,40,200,20, hwnd,(HMENU)ID_EDIT1,NULL,NULL);

    edit2 = CreateWindow("EDIT","",WS_VISIBLE | WS_CHILD | WS_BORDER,
                 20,70,200,20, hwnd,(HMENU)ID_EDIT2,NULL,NULL);

    CreateWindow("BUTTON","+",
                 WS_VISIBLE | WS_CHILD,
                 20,110,40,30, hwnd,(HMENU)ID_ADD,NULL,NULL);

    CreateWindow("BUTTON","-",
                 WS_VISIBLE | WS_CHILD,
                 70,110,40,30, hwnd,(HMENU)ID_SUB,NULL,NULL);

    CreateWindow("BUTTON","*",
                 WS_VISIBLE | WS_CHILD,
                 120,110,40,30, hwnd,(HMENU)ID_MUL,NULL,NULL);

    CreateWindow("BUTTON","/",
                 WS_VISIBLE | WS_CHILD,
                 170,110,40,30, hwnd,(HMENU)ID_DIV,NULL,NULL);


    while(GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return msg.wParam;
}