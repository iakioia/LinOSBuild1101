#pragma once
#include<iostream>
#include<string>
#include<Windows.h>
#include<fstream>
using namespace std;

class GameMainClass {
public:
    // 构造函数，初始化所有成员变量
    GameMainClass(string username, int cstdsl, int csmoney, int csxmsl, int csxgsl, int cslv, int csexp) {
        Username = username;
        tiandNum = cstdsl;
        money = csmoney;
        xiaomNum = csxmsl;
        xigNum = csxgsl;
        lv = cslv;
        exp = csexp;
        // 初始化所有库存相关变量
        chengsxiaomNum = 0;
        chengsxigNum = 0;
        InTianxiaomNum = 0;
        InTianxigNum = 0;
    }

    void Printnm() {
        printnm();
    }

    void RunGameMain() {
        load();  // 加载存档，如果没有存档则使用初始值
        menu();
    }

private:
    string Username;
    int tiandNum;
    int money;
    int xiaomNum;
    int chengsxiaomNum;  // 成熟的小麦数量
    int InTianxiaomNum;  // 田里的小麦数量
    int xigNum;
    int chengsxigNum;    // 成熟的西瓜数量
    int InTianxigNum;    // 田里的西瓜数量
    int lv;
    int exp;

    void printnm() {
        cout << Username;
    }

    // 保存游戏数据，添加文件操作检查
    void save() {
        ofstream ofs("game_data.dat", ios::out | ios::binary);
        if (!ofs.is_open()) {
            cout << "存档失败！无法打开文件，请检查权限。" << endl;
            system("pause");
            return;
        }

        ofs.write((char*)(&tiandNum), sizeof(tiandNum));
        ofs.write((char*)(&money), sizeof(money));
        ofs.write((char*)(&xiaomNum), sizeof(xiaomNum));
        ofs.write((char*)(&chengsxiaomNum), sizeof(chengsxiaomNum));
        ofs.write((char*)(&InTianxiaomNum), sizeof(InTianxiaomNum));
        ofs.write((char*)(&xigNum), sizeof(xigNum));
        ofs.write((char*)(&chengsxigNum), sizeof(chengsxigNum));
        ofs.write((char*)(&InTianxigNum), sizeof(InTianxigNum));
        ofs.write((char*)(&lv), sizeof(lv));
        ofs.write((char*)(&exp), sizeof(exp));

        ofs.close();
        cout << "存档成功！" << endl;
    }

    // 加载游戏数据，添加文件检查
    void load() {
        ifstream ifs("game_data.dat", ios::in | ios::binary);
        if (!ifs.is_open()) {
            cout << "未找到存档文件，将使用初始数据开始游戏。" << endl;
            system("pause");
            return;
        }

        ifs.read((char*)(&tiandNum), sizeof(tiandNum));
        ifs.read((char*)(&money), sizeof(money));
        ifs.read((char*)(&xiaomNum), sizeof(xiaomNum));
        ifs.read((char*)(&chengsxiaomNum), sizeof(chengsxiaomNum));
        ifs.read((char*)(&InTianxiaomNum), sizeof(InTianxiaomNum));
        ifs.read((char*)(&xigNum), sizeof(xigNum));
        ifs.read((char*)(&chengsxigNum), sizeof(chengsxigNum));
        ifs.read((char*)(&InTianxigNum), sizeof(InTianxigNum));
        ifs.read((char*)(&lv), sizeof(lv));
        ifs.read((char*)(&exp), sizeof(exp));

        ifs.close();
        cout << "存档加载成功！" << endl;
        system("pause");
        system("cls");
    }

    // 等待作物成熟，修复收获逻辑和显示问题
    // ReSharper disable once CppDFAConstantParameter
    void gj(int sec = 60) {
        // 只显示一次提示信息
        cout << "正在等待农作物成熟..." << endl;
        cout << "在田里有" << InTianxiaomNum << "株小麦(需60秒成熟),"
             << InTianxigNum << "株西瓜苗(需60秒成熟)!" << endl;

        // 倒计时显示
        for(int i = 1; i <= sec; i++) {
            printf("还剩余%d秒即可收获啦!\r", sec - i);  // 使用\r回到行首，避免刷屏
            Sleep(1000);  // 准确等待1秒
        }

        // 成熟后收获作物
        chengsxiaomNum += InTianxiaomNum;  // 小麦加入库存
        chengsxigNum += InTianxigNum;      // 西瓜加入库存

        // 清空田里的作物
        InTianxiaomNum = 0;
        InTianxigNum = 0;

        cout << endl << "收获完成！获得了" << chengsxiaomNum << "个小麦和"
             << chengsxigNum << "个西瓜！" << endl;

        save();
        system("pause");
        system("cls");  // 等待结束后清屏
    }

    // 播种功能，修复判断逻辑
    void bz(int bozXiaom, int bozXig) {
        // 检查种子是否足够
        if (bozXiaom > xiaomNum || bozXig > xigNum) {
            cout << "种子不足，请先到商店购买！" << endl;
            system("pause");
            system("cls");
            return;
        }

        // 检查是否播种了负数
        if (bozXiaom < 0 || bozXig < 0) {
            cout << "播种数量不能为负数！" << endl;
            system("pause");
            system("cls");
            return;
        }

        printf("你种下了%d个小麦种子和%d个西瓜苗\n", bozXiaom, bozXig);
        InTianxiaomNum = bozXiaom;
        InTianxigNum = bozXig;
        xiaomNum -= bozXiaom;
        xigNum -= bozXig;

        cout << "现在要开始等待成熟吗?(输入Y为要,输入N为不要)";
        char ch;
        cin >> ch;
        save();

        if(ch == 'Y' || ch == 'y') {
            system("cls");
            gj();
        } else {
            system("cls");
        }
    }

    // 升级功能
    void levelup() {
        while (exp >= 1000) {  // 使用while支持一次升级多级
            printf("恭喜你升级了！现在等级为%d级\n", lv + 1);
            lv++;
            exp -= 1000;
        }
        save();
    }

    // 商店功能，修复价格和库存扣减错误
    void shop() {
        bool loop = true;
        while (loop) {  // 使用while循环替代goto
            system("cls");
            // 显示商店菜单和当前库存
            printf("===== 商店 =====\n");
            printf("1. 出售小麦 (当前有%d个, 每个5元)\n", chengsxiaomNum);
            printf("2. 出售西瓜 (当前有%d个, 每个15元)\n", chengsxigNum);
            printf("3. 购买西瓜种子 (每个7元, 当前有%d个)\n", xigNum);
            printf("4. 购买小麦种子 (每个3元, 当前有%d个)\n", xiaomNum);
            printf("5. 返回主菜单\n");
            printf("你的金钱: %d元\n", money);
            printf("请输入选项: ");

            int choi;
            cin >> choi;

            switch(choi) {
                case 1:  // 出售小麦
                    if (chengsxiaomNum <= 0) {
                        cout << "你没有小麦可以出售！" << endl;
                        system("pause");
                        break;
                    }

                    printf("小麦共有%d个,你要出售多少个?", chengsxiaomNum);
                    int xmn;
                    cin >> xmn;

                    if (xmn <= 0 || xmn > chengsxiaomNum) {
                        cout << "输入错误，请输入有效数量！" << endl;
                        system("pause");
                        break;
                    }

                    int tmpmoney = xmn * 5;
                    int tmpexp = xmn * 50;
                    printf("你出售了%d个小麦,获得了%d元,经验值加了%d!\n", xmn, tmpmoney, tmpexp);
                    printf("目前剩余%d个小麦\n", chengsxiaomNum - xmn);

                    money += tmpmoney;
                    exp += tmpexp;
                    chengsxiaomNum -= xmn;

                    levelup();
                    system("pause");
                    break;

                case 2:  // 出售西瓜
                    if (chengsxigNum <= 0) {
                        cout << "你没有西瓜可以出售！" << endl;
                        system("pause");
                        break;
                    }

                    printf("西瓜共有%d个,你要出售多少个?", chengsxigNum);
                    int xgn;
                    cin >> xgn;

                    if (xgn <= 0 || xgn > chengsxigNum) {
                        cout << "输入错误，请输入有效数量！" << endl;
                        system("pause");
                        break;
                    }

                    int tmpmoney2 = xgn * 15;  // 修复西瓜价格
                    int tmpexp2 = xgn * 50;
                    printf("你出售了%d个西瓜,获得了%d元,经验值加了%d!\n", xgn, tmpmoney2, tmpexp2);
                    printf("目前剩余%d个西瓜\n", chengsxigNum - xgn);

                    money += tmpmoney2;
                    exp += tmpexp2;
                    chengsxigNum -= xgn;  // 修复库存扣减

                    levelup();
                    system("pause");
                    break;

                case 3:  // 购买西瓜种子
                    cout << "你要购买多少个西瓜种子?";
                    int willget1;
                    cin >> willget1;

                    if (willget1 <= 0) {
                        cout << "购买数量必须为正数！" << endl;
                        system("pause");
                        break;
                    }

                    int needmoney = willget1 * 7;
                    if (money < needmoney) {
                        cout << "金钱不足，无法购买！" << endl;
                        system("pause");
                        break;
                    }

                    xigNum += willget1;
                    money -= needmoney;
                    cout << "购买成功！现在有" << xigNum << "个西瓜种子" << endl;
                    system("pause");
                    break;

                case 4:  // 购买小麦种子
                    cout << "你要购买多少个小麦种子?";
                    int willget2;
                    cin >> willget2;

                    if (willget2 <= 0) {
                        cout << "购买数量必须为正数！" << endl;
                        system("pause");
                        break;
                    }

                    int needmoney2 = willget2 * 3;  // 修复小麦种子价格
                    if (money < needmoney2) {
                        cout << "金钱不足，无法购买！" << endl;
                        system("pause");
                        break;
                    }

                    xiaomNum += willget2;
                    money -= needmoney2;
                    cout << "购买成功！现在有" << xiaomNum << "个小麦种子" << endl;
                    system("pause");
                    break;

                case 5:  // 返回主菜单
                    loop = false;
                    system("cls");
                    break;

                default:
                    cout << "无效选项，请重新输入！" << endl;
                    system("pause");
            }
        }
        save();
    }

    // 显示当前库存
    void showInventory() {
        system("cls");
        cout << "===== 我的库存 =====" << endl;
        cout << "小麦种子: " << xiaomNum << "个" << endl;
        cout << "西瓜种子: " << xigNum << "个" << endl;
        cout << "成熟小麦: " << chengsxiaomNum << "个" << endl;
        cout << "成熟西瓜: " << chengsxigNum << "个" << endl;
        cout << "田里小麦: " << InTianxiaomNum << "个" << endl;
        cout << "田里西瓜: " << InTianxigNum << "个" << endl;
        cout << "====================" << endl;
        system("pause");
        system("cls");
    }

    // 主菜单，增加库存查看和确认退出
    void menu() {
        while (true) {
            cout << "===== 农场主菜单 =====" << endl;
            cout << "你好, " << Username << endl;
            cout << "金钱: " << money << "元" << endl;
            cout << "等级: " << lv << "级" << endl;
            cout << "经验值: " << exp << "/1000" << endl;
            cout << "1. 前去播种" << endl;
            cout << "2. 等待作物成熟" << endl;
            cout << "3. 查看库存" << endl;
            cout << "4. 前往商店" << endl;
            cout << "5. 存档" << endl;
            cout << "6. 退出游戏" << endl;
            cout << "请选择操作: ";

            int choice;
            cin >> choice;

            switch(choice) {
                case 1:
                    cout << "请输入要播种的小麦和西瓜数量(用空格分隔): ";
                    int t1, t2;
                    cin >> t1 >> t2;
                    bz(t1, t2);
                    break;

                case 2:
                    if (InTianxiaomNum == 0 && InTianxigNum == 0) {
                        cout << "田里没有作物需要成熟！" << endl;
                        system("pause");
                        system("cls");
                    } else {
                        gj();
                    }
                    break;

                case 3:
                    showInventory();
                    break;

                case 4:
                    shop();
                    break;

                case 5:
                    save();
                    system("pause");
                    system("cls");
                    break;

                case 6:
                    cout << "确定要退出游戏吗？(Y/N)";
                    char confirm;
                    cin >> confirm;
                    if (confirm == 'Y' || confirm == 'y') {
                        cout << "感谢游玩，再见！" << endl;
                        return;
                    }
                    system("cls");
                    break;

                default:
                    cout << "无效选项，请重新输入！" << endl;
                    system("pause");
                    system("cls");
            }
        }
    }
};

inline void Interface_zt() {
    // SetConsoleOutputCP(65001);  // 支持中文显示
    // 初始化游戏数据
    GameMainClass player("玩家", 20, 1000, 10, 10, 1, 0);
    player.RunGameMain();
}
