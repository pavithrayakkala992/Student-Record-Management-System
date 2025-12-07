#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.txt"

HWND hRoll, hName, hCGPA, hYear, hSection, hOutput;

HBRUSH bgBrush, labelBrush, editBrush, outputBrush;

void msg(const char* m){ MessageBoxA(NULL,m,"INFO",MB_OK); }

// =============== ADD STUDENT ===============
void addStudent(){
    char r[10], n[50], c[10], y[10], s[10];
    GetWindowTextA(hRoll, r, 10);
    GetWindowTextA(hName, n, 50);
    GetWindowTextA(hCGPA, c, 10);
    GetWindowTextA(hYear, y, 10);
    GetWindowTextA(hSection, s, 10);

    FILE *fp = fopen(FILE_NAME, "a");
    if(!fp){ msg("FILE ERROR"); return; }

    fprintf(fp, "%d %s %.2f %d %s\n",
            atoi(r), n, atof(c), atoi(y), s);

    fclose(fp);
    msg("ADDED SUCCESSFULLY");
}

// =============== DISPLAY STUDENTS ===============
void displayStudents(){
    FILE *fp = fopen(FILE_NAME, "r");
    if(!fp){ msg("NO DATA"); return; }

    char buff[12000] =
        "ROLL     NAME               CGPA    YEAR   SEC\n"
        "------------------------------------------------------\n\n";

    int roll, year;
    char name[50], sec[10];
    float cgpa;

    while(fscanf(fp, "%d %s %f %d %s", &roll, name, &cgpa, &year, sec) == 5){
        char line[300];
        sprintf(line, "%-8d %-18s %-7.2f %-6d %-4s\n\n",
                roll, name, cgpa, year, sec);
        strcat(buff, line);
    }
    fclose(fp);

    SetWindowTextA(hOutput, buff);
}

// =============== SEARCH STUDENT ===============
void searchStudent(){
    char x[10]; GetWindowTextA(hRoll,x,10);
    int find = atoi(x);

    FILE *fp = fopen(FILE_NAME,"r");
    if(!fp){ msg("NO FILE"); return; }

    int r, y;
    char n[50], sec[10];
    float c;

    while(fscanf(fp,"%d %s %f %d %s",&r,n,&c,&y,sec)==5){
        if(r == find){
            char s[200];
            sprintf(s, "FOUND:\nROLL=%d\nNAME=%s\nCGPA=%.2f\nYEAR=%d\nSECTION=%s",
                    r, n, c, y, sec);
            msg(s);
            fclose(fp);
            return;
        }
    }
    msg("NOT FOUND");
    fclose(fp);
}

// =============== UPDATE STUDENT ===============
void updateStudent(){
    char r[10], n2[50], cg[10], y[10], sec[10];
    GetWindowTextA(hRoll,r,10);
    GetWindowTextA(hName,n2,50);
    GetWindowTextA(hCGPA,cg,10);
    GetWindowTextA(hYear,y,10);
    GetWindowTextA(hSection,sec,10);

    FILE *fp=fopen(FILE_NAME,"r");
    FILE *tmp=fopen("temp.txt","w");
    if(!fp||!tmp){ msg("ERROR"); return; }

    int roll, yr;
    char nm[50], s[10];
    float cgpa;
    int ok=0;

    while(fscanf(fp,"%d %s %f %d %s",&roll,nm,&cgpa,&yr,s)==5){
        if(roll==atoi(r)){
            fprintf(tmp,"%d %s %.2f %d %s\n",
                    roll, n2, atof(cg), atoi(y), sec);
            ok=1;
        } else {
            fprintf(tmp,"%d %s %.2f %d %s\n",roll,nm,cgpa,yr,s);
        }
    }

    fclose(fp);
    fclose(tmp);
    remove(FILE_NAME);
    rename("temp.txt",FILE_NAME);

    msg(ok ? "UPDATED SUCCESSFULLY" : "ROLL NOT FOUND");
}

// =============== DELETE STUDENT ===============
void deleteStudent(){
    char r[10]; GetWindowTextA(hRoll,r,10);
    int del = atoi(r);

    FILE *fp=fopen(FILE_NAME,"r");
    FILE *tmp=fopen("temp.txt","w");
    if(!fp||!tmp){ msg("ERROR"); return; }

    int roll, yr;
    char nm[50], sec[10];
    float cgpa;
    int ok=0;

    while(fscanf(fp,"%d %s %f %d %s",&roll,nm,&cgpa,&yr,sec)==5){
        if(roll != del)
            fprintf(tmp,"%d %s %.2f %d %s\n",roll,nm,cgpa,yr,sec);
        else ok=1;
    }

    fclose(fp);
    fclose(tmp);
    remove(FILE_NAME);
    rename("temp.txt",FILE_NAME);

    msg(ok ? "DELETED SUCCESSFULLY" : "ROLL NOT FOUND");
}

////////////////////////////////////////////////////////
//               CUSTOM BLUE BUTTONS
////////////////////////////////////////////////////////
void DrawButton(LPDRAWITEMSTRUCT dis, COLORREF color)
{
    char text[50];
    GetWindowTextA(dis->hwndItem, text, 50);

    HBRUSH br = CreateSolidBrush(color);
    FillRect(dis->hDC, &dis->rcItem, br);

    SetBkMode(dis->hDC, TRANSPARENT);
    SetTextColor(dis->hDC, RGB(255,255,255));

    DrawTextA(dis->hDC, text, -1, (RECT*)&dis->rcItem,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    DeleteObject(br);
}

////////////////////////////////////////////////////////
//                    WINDOW PROC
////////////////////////////////////////////////////////
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM w, LPARAM l){

    switch(msg){

    case WM_CREATE: {

        bgBrush    = CreateSolidBrush(RGB(220,240,255));
        labelBrush = CreateSolidBrush(RGB(170,200,255));
        editBrush  = CreateSolidBrush(RGB(255,255,255));
        outputBrush= CreateSolidBrush(RGB(210,230,255));

        // Labels
        CreateWindowA("STATIC","ROLL",WS_VISIBLE|WS_CHILD,20,20,70,25,hwnd,NULL,NULL,NULL);
        CreateWindowA("STATIC","NAME",WS_VISIBLE|WS_CHILD,20,60,70,25,hwnd,NULL,NULL,NULL);
        CreateWindowA("STATIC","CGPA",WS_VISIBLE|WS_CHILD,20,100,70,25,hwnd,NULL,NULL,NULL);
        CreateWindowA("STATIC","YEAR",WS_VISIBLE|WS_CHILD,20,140,70,25,hwnd,NULL,NULL,NULL);
        CreateWindowA("STATIC","SECTION",WS_VISIBLE|WS_CHILD,20,180,70,25,hwnd,NULL,NULL,NULL);

        // Inputs
        hRoll    = CreateWindowA("EDIT","",WS_VISIBLE|WS_CHILD|WS_BORDER,110,20,200,25,hwnd,NULL,NULL,NULL);
        hName    = CreateWindowA("EDIT","",WS_VISIBLE|WS_CHILD|WS_BORDER,110,60,200,25,hwnd,NULL,NULL,NULL);
        hCGPA    = CreateWindowA("EDIT","",WS_VISIBLE|WS_CHILD|WS_BORDER,110,100,200,25,hwnd,NULL,NULL,NULL);
        hYear    = CreateWindowA("EDIT","",WS_VISIBLE|WS_CHILD|WS_BORDER,110,140,200,25,hwnd,NULL,NULL,NULL);
        hSection = CreateWindowA("EDIT","",WS_VISIBLE|WS_CHILD|WS_BORDER,110,180,200,25,hwnd,NULL,NULL,NULL);

        // Blue shades for all buttons
        CreateWindowA("BUTTON","ADD",WS_VISIBLE|WS_CHILD|BS_OWNERDRAW,20,230,80,35,hwnd,(HMENU)1,NULL,NULL);
        CreateWindowA("BUTTON","DISPLAY",WS_VISIBLE|WS_CHILD|BS_OWNERDRAW,120,230,80,35,hwnd,(HMENU)2,NULL,NULL);
        CreateWindowA("BUTTON","SEARCH",WS_VISIBLE|WS_CHILD|BS_OWNERDRAW,220,230,80,35,hwnd,(HMENU)3,NULL,NULL);
        CreateWindowA("BUTTON","UPDATE",WS_VISIBLE|WS_CHILD|BS_OWNERDRAW,320,230,80,35,hwnd,(HMENU)4,NULL,NULL);
        CreateWindowA("BUTTON","DELETE",WS_VISIBLE|WS_CHILD|BS_OWNERDRAW,420,230,80,35,hwnd,(HMENU)5,NULL,NULL);
        CreateWindowA("BUTTON","EXIT",WS_VISIBLE|WS_CHILD|BS_OWNERDRAW,520,230,80,35,hwnd,(HMENU)6,NULL,NULL);

        // Output box
        hOutput = CreateWindowA("EDIT","",WS_VISIBLE|WS_CHILD|WS_BORDER|
                                ES_MULTILINE|ES_AUTOVSCROLL|WS_VSCROLL,
                                20,280,580,280,hwnd,NULL,NULL,NULL);

        // FIXED-WIDTH FONT FOR ALIGNMENT
        HFONT hFont = CreateFontA(18,0,0,0,FW_NORMAL,0,0,0,ANSI_CHARSET,
                                  OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,
                                  DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN,
                                  "Courier New");

        SendMessageA(hOutput, WM_SETFONT, (WPARAM)hFont, TRUE);

    } break;

    case WM_ERASEBKGND: {
        RECT rc; GetClientRect(hwnd,&rc);
        FillRect((HDC)w, &rc, bgBrush);
        return TRUE;
    }

    case WM_CTLCOLORSTATIC: return (LRESULT)labelBrush;
    case WM_CTLCOLOREDIT:   return (LRESULT)editBrush;

    case WM_DRAWITEM:
        switch(w){
            case 1: DrawButton((LPDRAWITEMSTRUCT)l, RGB(80,140,255)); break;
            case 2: DrawButton((LPDRAWITEMSTRUCT)l, RGB(70,120,230)); break;
            case 3: DrawButton((LPDRAWITEMSTRUCT)l, RGB(60,110,210)); break;
            case 4: DrawButton((LPDRAWITEMSTRUCT)l, RGB(50,100,190)); break;
            case 5: DrawButton((LPDRAWITEMSTRUCT)l, RGB(40,90,170)); break;
            case 6: DrawButton((LPDRAWITEMSTRUCT)l, RGB(20,60,120)); break;
        }
        return TRUE;

    case WM_COMMAND:
        switch(LOWORD(w)){
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: PostQuitMessage(0); break;
        }
        break;

    case WM_DESTROY: PostQuitMessage(0); break;
    }

    return DefWindowProc(hwnd,msg,w,l);
}

////////////////////////////////////////////////////////
//                        WINMAIN
////////////////////////////////////////////////////////
int WINAPI WinMain(HINSTANCE h, HINSTANCE, LPSTR, int show){

    WNDCLASSA wc = {0};
    wc.hInstance = h;
    wc.lpfnWndProc = WndProc;
    wc.lpszClassName = "StudentGUIClass";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);

    RegisterClassA(&wc);

    CreateWindowA("StudentGUIClass","STUDENT MANAGEMENT SYSTEM - BLUE UI",
                  WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                  200,100,640,620,
                  NULL,NULL,h,NULL);

    MSG msg;
    while(GetMessage(&msg,NULL,0,0)){
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}