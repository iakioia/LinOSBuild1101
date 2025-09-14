#pragma once
#include <iostream>
#include<Windows.h>
//#include"game/zt.h"
using namespace std;
const int addonsAppNum=4;
inline string addonslist[addonsAppNum]={
    "关于Addons",
    "[作者修复中...]",
    "[占位]",
    "返回系统"
};
inline void AboutAddons() {
    system("cls");
    cout<<"LinOS Addons\nPowered by Lin114514\nAddonsVersion:1.0.32456\n";
    system("pause");
}
inline void addonsmain() {
    system("cls");
    int UPDOWNchoise=2;
    bool running=true;
    while(running) {
        cout<<"请选择addons组件:\n";
        for(int i=0;i<addonsAppNum;i++) {
            if (i==UPDOWNchoise) {
                cout<<"\033[7m";
            }
            cout<<i+1<<". "<<addonslist[i]<<endl;
            cout<<"\033[0m";
            
    	}
            if (GetAsyncKeyState(VK_UP) & 0x8000) {
                UPDOWNchoise = max(0, UPDOWNchoise - 1);
                Sleep(100); // 防止快速切换
            }
            if (GetAsyncKeyState(VK_DOWN) & 0x8000) {
                UPDOWNchoise = min(addonsAppNum - 1, UPDOWNchoise + 1);
                Sleep(100);
            }
            if (GetAsyncKeyState(VK_RETURN) & 0x8000) {
                system("cls");
                switch (UPDOWNchoise) {
                    case 0:
                        AboutAddons();
                        break;
                    case 1:
//                        Interface_zt();
                        break;
                    case 2:
                        break;
                    case 3:
                        running=false;
                }
                
            }
			Sleep(500);
            system("cls");
            
        }
}
