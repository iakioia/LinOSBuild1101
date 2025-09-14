#pragma once
#include<iostream>
#include<Windows.h>
#include<string>
#include<fstream>
#include<ctime>
#include"addons/addons.h"
#define LinOSVer "1.1.02"
#define LinOSBuild 1101
#define LinOSPowered "Lin114514"
#define LinOSInstallHead "LinOSv1.0.01安装程序\n"
// 文本颜色定义
#define RESET       "\033[0m"      // 重置所有属性
#define BLACK       "\033[30m"      // 黑色文本
#define RED         "\033[31m"      // 红色文本
#define GREEN       "\033[32m"      // 绿色文本
#define YELLOW      "\033[33m"      // 黄色文本
#define BLUE        "\033[34m"      // 蓝色文本
#define MAGENTA     "\033[35m"      // 品红色文本
#define CYAN        "\033[36m"      // 青色文本
#define WHITE       "\033[37m"      // 白色文本
using namespace std;
inline int UserID;
inline string UserName;
inline const int AppNum=8;
inline const string AppList[AppNum]={
    "关闭LinOS",
    "关于",
    "cmd",
    "千万别点",
    "[占位]",
    "Addons",
    "更新日志",
    "寻求互联网帮助"
};
inline void Data_Save();
inline void Data_Load();
inline void LinOS_Setup(string Message="",bool shutdown=false);
inline void Install_LinOS();
inline void InSystem();
// 从文件加载用户数据
inline void InitRandom() {
    srand(time(0));
}
inline int GetRandom(int min,int max) {
    return rand()%(max-min+1)+min;
}
inline void Data_Load() {
    ifstream UserFile("userdata.dat", ios::binary);

    // 如果文件打开失败，使用默认值
    if (!UserFile.is_open()) {
        // cerr << "警告：无法打开用户数据文件，使用默认值\n";
        UserID = 3301;
        UserName = "nul";
        return;
    }

    // 读取用户ID
    UserFile.read(reinterpret_cast<char*>(&UserID), sizeof(UserID));

    // 读取用户名长度和内容
    size_t name_len;
    UserFile.read(reinterpret_cast<char*>(&name_len), sizeof(name_len));
    UserName.resize(name_len);
    UserFile.read(&UserName[0], name_len);

    // 检查是否读取成功
    if (UserFile.fail()) {
        cerr << "警告：用户数据文件损坏，使用默认值\n";
        UserID = 3301;
        UserName = "nul";
    } else {
        cout << "用户数据加载成功\n";
    }

    UserFile.close();
}
// 将用户数据保存到文件
inline void Data_Save() {
    ofstream UserFile("userdata.dat", ios::binary | ios::trunc);

    // 检查文件是否打开成功
    if (!UserFile.is_open()) {
        cerr << "错误：无法保存用户数据文件\n";
        return;
    }

    // 写入用户ID
    UserFile.write(reinterpret_cast<const char*>(&UserID), sizeof(UserID));

    // 写入用户名长度和内容
    size_t name_len = UserName.size();
    UserFile.write(reinterpret_cast<const char*>(&name_len), sizeof(name_len));
    UserFile.write(UserName.c_str(), name_len);

    // 检查是否写入成功
    if (UserFile.fail()) {
        cerr << "错误：保存用户数据失败\n";
    } else {
        cout << "用户数据已保存\n";
    }

    UserFile.close();
}
inline void LinOS_Setup(string Message,bool shutdown) {
    Data_Load();
    if (UserName=="nul") {
        Install_LinOS();
    }
    system("cls");
    for (int i=1;i<=20;i++) {
        system("cls");
        cout<<"LinOS\n加载中\n"<<Message<<"\n\n";
        int loadn=i;
        cout<<" -------------------- \n";
        cout<<"|";
        for (int j=1;j<=loadn;j++) {
            cout<<"/";
        }
        for (int j=1;j<=20-loadn;j++) {
            cout<<" ";
        }
        cout<<"|\n";
        cout<<" -------------------- \n";
        Sleep(100);
    }
    if(!shutdown)InSystem();
}
inline void Install_LinOS() {
    // LinOS_Setup("LinOS安装程序正在启动...");
    cout<<LinOSInstallHead;
    cout<<"\n欢迎使用LinOS!\n现在你即将安装它\n如果你不安装,请按下F8,如要安装,请按下Enter";
    while (true) {
        if (GetAsyncKeyState(VK_F8)&0x8000) {
            cout<<"退出中";
            ExitProcess(0);
        }
        if (GetAsyncKeyState(VK_RETURN)&0x8000) {
            break;
        }
    }
    system("cls");
    while (true) {
        cout<<LinOSInstallHead;
        cout<<"请输入你的用户名:";
        string tmp;
        cin>>tmp;
        if (tmp=="nul") {
            cout<<"不合法的用户名\n";
            system("pause");
            system("cls");
        }else {
            UserName = tmp;
            UserID = tmp.length()*1803;
            break;
        }
    }
    system("cls");
    while (true) {
        cout<<LinOSInstallHead;
        cout<<"选择语言";
        cout<<"\n1.English\n2.汉语\n";
        int langChoise;
        cin>>langChoise;
        cout<<"已选择汉语";
        break;
    }
    system("cls");
    cout<<LinOSInstallHead;
    cout<<"你的系统即将同步...";
    Data_Save();
    Data_Load();
    system("cls");
    cout<<"安装程序正在配置...\n";
    cout<<GREEN<<"Finish:LinOS.lang.zh_hans\nFinish:LinOS.user.default\nFinish:LinOS.data\n"<<RESET;
    system("pause");
    system("cls");
}
inline void DoYouKnow() {
    const int dynn=3;
    string dyn[dynn]={
        "按上下键可以切换程序",
        "在cmd输入ver可以查看系统数据",
        "千万别点的按钮别点"
    };
    cout<<"你知道吗?";
    cout<<dyn[0]<<endl;
}
inline void About() {
    cout<<"版本"<<"LinOS"<<LinOSVer<<endl;
    cout<<"Build "<<LinOSBuild<<endl;
    cout<<"制作者"<<LinOSPowered;
    system("pause");
}
inline void cmd() {
    string Command;
    cout<<"LinOS [版本 1.0.02134.5435]\n"<<"(c) LinOS.保留所有权利.\n";
    while (true) {
        cout<<"C:\\LinOS\\System\\CMD>";
        cin>>Command;
        if (Command=="exit") {
            system("pause");
            return;
        }else if (Command=="help") {
            cout<<"LinOS帮助\n详见\033[7mljs24030000-fkwzx.wordpress.com/LinOShelp\033[30m";
            system("pause");
        }else if (Command=="ver") {
            About();
        }else {
            cout<<'"'<<Command<<"\"不是一个指令 请输入help 如要退出cmd输入exit";
        }
    }
}
inline void UpdateLog() {
    system("cls");
    cout<<"LinOS更新日志";
    cout<<"版本1001:基础系统更新";//build1001
    cout<<endl; 
    cout<<"版本1101:增加Addons";
    cout<<endl;
    system("pause");
}
inline void InSystem() {
    system("cls");
    cout << "欢迎!" << UserName << "\n";
    cout << BLUE << "登录中...\n" << RESET;
    DoYouKnow();
    system("pause");
    system("cls");
    cout << GREEN << "登录成功!" << RESET << "\n";
    system("pause");

    int UPDOWNchoise = 4;
    bool running = true;

    while (running) {
        system("cls"); // 清屏
        cout << "请选择程序:\n";

        // 显示所有菜单项，当前选中项高亮
        for (int i = 0; i < AppNum; i++) {
            if (i == UPDOWNchoise) {
                cout << "\033[7m"; // 反显模式（高亮）
            }
            cout << i + 1 << ". " << AppList[i] << "\n";
            cout << RESET; // 重置样式
        }

        // 处理按键
        if (GetAsyncKeyState(VK_UP) & 0x8000) {
            UPDOWNchoise = max(0, UPDOWNchoise - 1);
            Sleep(200); // 防止快速切换
        }
        if (GetAsyncKeyState(VK_DOWN) & 0x8000) {
            UPDOWNchoise = min(AppNum - 1, UPDOWNchoise + 1);
            Sleep(200);
        }
        if (GetAsyncKeyState(VK_RETURN) & 0x8000) { // 处理回车确认
            system("cls");
            // 根据选择执行相应操作
            switch (UPDOWNchoise) {
                case 0: // 关闭LinOS
                    running = false;
                    break;
                case 1: // 关于
                    About();
                    break;
                case 2: // cmd
                    cmd();
                    break;
                case 3: // 千万别点
                    UserName="nul";
                    UserID=3301;
                    Data_Save();
                    ExitProcess(0);
                case 4:
                    break;
                case 5:
                    addonsmain();
                    break;
                case 6:
                    UpdateLog();
                    break;
                case 7:
                    system("start https://ljs24030000-fkwzx.wordpress.com/linoshelp");
                    break;
            }

            // if (running) { // 如果没有退出，等待用户确认
            //     system("pause");
            // }
            Sleep(500);
        }
    }
    Data_Save();
    cout<<endl;
    LinOS_Setup("正在关机",true);
}
