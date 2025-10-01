// 引入标准库：stdio（输入输出）、stdlib（内存分配/释放）、string（字符串处理）
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// -------------------------- 1. 枚举类型定义（状态/类型分类） --------------------------
/**
 * 菜单模式枚举：区分当前菜单的操作状态
 * - NORMAL_MODE：普通模式（导航菜单，无参数编辑）
 * - CHANGE_MODE：编辑模式（仅参数项可用，用于调整参数值）
 */
typedef enum { NORMAL_MODE, CHANGE_MODE } MenuMode;

/**
 * 菜单项类型枚举：区分不同功能的菜单项
 * - SUBMENU：子菜单（可进入下一级菜单，如"LED Control"）
 * - PARAMETER：参数项（可编辑数值，如"LED_Speed: 0"）
 * - FUNCTION：功能项（执行特定动作，如"LED_Test"、"Show Triangle"）
 */
typedef enum { SUBMENU, PARAMETER, FUNCTION } ItemType;

/**
 * 功能类型枚举：定义功能项的具体动作（与FunctionType绑定）
 * - LED_TEST：执行LED测试（输出"LED OK"）
 * - SHOW_TRIANGLE：显示高度为3的等边三角形（*组成）
 */
typedef enum { LED_TEST, SHOW_TRIANGLE } FunctionType;

// -------------------------- 2. 菜单结构体定义（核心数据结构） --------------------------
/**
 * 菜单项结构体：封装不同类型菜单项的共性与特性
 * - 共性：所有菜单项都有名称（name）和类型（type）
 * - 特性：用联合体（union）存储不同类型的专属数据（节省内存，避免冗余）
 */
typedef struct MenuItem {
    char* name;          // 菜单项名称（如"Main Menu"、"LED_Speed"）
    ItemType type;       // 菜单项类型（SUBMENU/PARAMETER/FUNCTION）
    union {              // 联合体：不同类型菜单项的专属数据（互斥存储）
        // 子菜单专属数据：子项数组 + 子项数量
        struct {
            struct MenuItem** children;  // 子菜单项数组（动态扩展）
            int childCount;              // 子菜单项数量
        } submenu;
        
        // 参数项专属数据：指向参数值的指针（通过指针修改原始变量）
        int* paramValue;
        
        // 功能项专属数据：绑定的功能类型（如LED_TEST）
        FunctionType func;
    } data;
} MenuItem;

// -------------------------- 3. 菜单工具函数（创建/添加/显示/释放） --------------------------
/**
 * 创建子菜单类型的菜单项
 * @param name 子菜单名称（如"LED Control"）
 * @return 指向新创建子菜单的指针（动态分配内存）
 */
MenuItem* createSubmenu(const char* name) {
    // 1. 为结构体分配内存
    MenuItem* item = (MenuItem*)malloc(sizeof(MenuItem));
    // 2. 为菜单名称分配内存（+1存储字符串结束符'\0'）
    item->name = (char*)malloc(strlen(name) + 1);
    strcpy(item->name, name);  // 复制名称到内存
    // 3. 初始化子菜单类型：类型为SUBMENU，初始无子女（指针NULL，数量0）
    item->type = SUBMENU;
    item->data.submenu.children = NULL;
    item->data.submenu.childCount = 0;
    return item;
}

/**
 * 创建参数类型的菜单项
 * @param name 参数项名称（如"LED_Speed"）
 * @param paramPtr 指向参数值的指针（关联原始变量，实现值的修改）
 * @return 指向新创建参数项的指针
 */
MenuItem* createParameter(const char* name, int* paramPtr) {
    MenuItem* item = (MenuItem*)malloc(sizeof(MenuItem));
    item->name = (char*)malloc(strlen(name) + 1);
    strcpy(item->name, name);
    // 初始化参数类型：类型为PARAMETER，绑定参数指针
    item->type = PARAMETER;
    item->data.paramValue = paramPtr;  // 指向原始参数变量（如ledSpeed）
    return item;
}

/**
 * 创建功能类型的菜单项
 * @param name 功能项名称（如"LED_Test"）
 * @param func 绑定的功能类型（如LED_TEST）
 * @return 指向新创建功能项的指针
 */
MenuItem* createFunction(const char* name, FunctionType func) {
    MenuItem* item = (MenuItem*)malloc(sizeof(MenuItem));
    item->name = (char*)malloc(strlen(name) + 1);
    strcpy(item->name, name);
    // 初始化功能类型：类型为FUNCTION，绑定功能动作
    item->type = FUNCTION;
    item->data.func = func;  // 关联具体功能（如执行LED测试）
    return item;
}

/**
 * 为子菜单添加子项（动态扩展子菜单的子项列表）
 * @param parent 父菜单（必须是SUBMENU类型，如"LED Control"）
 * @param child 要添加的子项（可以是SUBMENU/PARAMETER/FUNCTION类型）
 */
void addChild(MenuItem* parent, MenuItem* child) {
    // 1. 父菜单子项数量+1（新增一个子项）
    parent->data.submenu.childCount++;
    // 2. 动态扩展子项数组内存：realloc保留原有数据，扩展到新大小
    parent->data.submenu.children = (MenuItem**)realloc(
        parent->data.submenu.children,
        parent->data.submenu.childCount * sizeof(MenuItem*)  // 新大小=子项数×指针大小
    );
    // 3. 将新子项添加到数组末尾（索引=子项数-1）
    parent->data.submenu.children[parent->data.submenu.childCount - 1] = child;
}

/**
 * 显示当前菜单状态（按题目格式要求输出）
 * @param currentMenu 当前要显示的菜单（必须是SUBMENU类型）
 * @param selectedIndex 当前选中的子项索引（从0开始）
 * @param mode 当前菜单模式（普通/编辑）
 */
void displayMenu(MenuItem* currentMenu, int selectedIndex, MenuMode mode) {
    // 1. 显示模式标识（题目要求：普通模式[normal mode]，编辑模式[change mode]）
    if (mode == NORMAL_MODE) {
        printf("[normal mode]\n");
    } else {
        printf("[change mode]\n");
    }
    
    // 2. 显示菜单标题（格式：=== 菜单名称 ===）
    printf("=== %s ===\n", currentMenu->name);
    
    // 3. 循环显示所有子项（区分选中/未选中，按类型显示内容）
    for (int i = 0; i < currentMenu->data.submenu.childCount; i++) {
        MenuItem* item = currentMenu->data.submenu.children[i];
        
        // 选中项前缀"->"，未选中项前缀三个空格（题目格式要求）
        if (i == selectedIndex) {
            printf("-> ");
        } else {
            printf("   ");
        }
        
        // 按子项类型显示内容：参数项需显示值，其他项仅显示名称
        if (item->type == PARAMETER) {
            printf("%s: %d\n", item->name, *(item->data.paramValue));  // 格式：参数名: 值
        } else {
            printf("%s\n", item->name);  // 子菜单/功能项仅显示名称
        }
    }
}

/**
 * 递归释放菜单内存（避免内存泄漏，必须从底层子项开始释放）
 * @param menu 要释放的菜单（从根菜单开始调用，会递归释放所有子项）
 */
void freeMenu(MenuItem* menu) {
    // 递归终止条件：菜单为空（避免空指针访问）
    if (menu == NULL) return;
    
    // 1. 先释放所有子项（子菜单可能嵌套，需递归释放底层）
    if (menu->type == SUBMENU) {  // 只有子菜单有子项，需循环释放
        for (int i = 0; i < menu->data.submenu.childCount; i++) {
            freeMenu(menu->data.submenu.children[i]);  // 递归释放子项
        }
        free(menu->data.submenu.children);  // 释放子项数组内存
    }
    
    // 2. 释放当前菜单的名称内存（单独分配的字符串）
    free(menu->name);
    // 3. 释放当前菜单结构体内存
    free(menu);
}

// -------------------------- 4. 功能实现函数（具体动作执行） --------------------------
/**
 * 执行"Show Triangle"功能：显示高度为3的等边三角形（题目要求格式）
 * 输出格式：
 *   *
 *  ***
 * *****
 */
void showTriangle() {
    printf("  *\n");   // 第一行：2个空格 + 1个*
    printf(" ***\n");  // 第二行：1个空格 + 3个*
    printf("*****\n"); // 第三行：0个空格 + 5个*
}

// -------------------------- 5. 主函数（核心逻辑：菜单构建+输入处理+导航控制） --------------------------
int main() {
    // ---------------- 5.1 初始化参数变量（题目要求初始值为0） ----------------
    int ledSpeed = 0;        // LED_Speed参数（初始0）
    int ledDirection = 0;    // LED_Direction参数（初始0）
    int kp = 0;              // KP参数（初始0）
    int ki = 0;              // KI参数（初始0）
    int kd = 0;              // KD参数（初始0）

    // ---------------- 5.2 构建菜单结构（严格遵循题目要求的层级） ----------------
    // 1. 根菜单：Main Menu（包含3个子菜单：LED Control、Image、PID）
    MenuItem* mainMenu = createSubmenu("Main Menu");
    
    // 2. 子菜单1：LED Control（包含2个参数项+1个功能项）
    MenuItem* ledControl = createSubmenu("LED Control");
    addChild(ledControl, createParameter("LED_Speed", &ledSpeed));    // 参数项：LED_Speed（关联ledSpeed变量）
    addChild(ledControl, createParameter("LED_Direction", &ledDirection));// 参数项：LED_Direction（关联ledDirection）
    addChild(ledControl, createFunction("LED_Test", LED_TEST));       // 功能项：LED_Test（绑定LED_TEST功能）
    
    // 3. 子菜单2：Image（包含1个功能项）
    MenuItem* imageMenu = createSubmenu("Image");
    addChild(imageMenu, createFunction("Show Triangle", SHOW_TRIANGLE));// 功能项：Show Triangle（绑定SHOW_TRIANGLE）
    
    // 4. 子菜单3：PID（包含3个参数项）
    MenuItem* pidMenu = createSubmenu("PID");
    addChild(pidMenu, createParameter("KP", &kp));  // 参数项：KP（关联kp变量）
    addChild(pidMenu, createParameter("KI", &ki));  // 参数项：KI（关联ki变量）
    addChild(pidMenu, createParameter("KD", &kd));  // 参数项：KD（关联kd变量）
    
    // 5. 将3个子菜单添加到主菜单（完成菜单层级构建）
    addChild(mainMenu, ledControl);
    addChild(mainMenu, imageMenu);
    addChild(mainMenu, pidMenu);

    // ---------------- 5.3 初始化导航状态（跟踪当前菜单位置与选中项） ----------------
    MenuItem* path[10];          // 导航路径栈：存储从根菜单到当前菜单的层级（最多10级）
    int selectedIndices[10];     // 选中索引栈：存储每个层级的当前选中项索引（与path对应）
    int pathDepth = 0;           // 路径深度：当前所在的菜单层级（初始0，进入主菜单后为1）
    MenuMode mode = NORMAL_MODE; // 初始模式：普通模式（题目要求程序启动为普通模式）
    
    // 初始状态：进入主菜单，选中第一个子项（LED Control，题目要求初始选中项）
    path[pathDepth] = mainMenu;          // 路径第0层：主菜单
    selectedIndices[pathDepth] = 0;      // 主菜单初始选中索引0（对应LED Control）
    pathDepth++;                         // 路径深度+1（当前在主菜单层级）

    // ---------------- 5.4 显示初始菜单（题目要求：程序启动后立即显示） ----------------
    displayMenu(path[pathDepth - 1], selectedIndices[pathDepth - 1], mode);
    // 注：pathDepth-1 是当前菜单在路径栈中的索引（因pathDepth已+1）

    // ---------------- 5.5 读取用户输入（处理批量命令，如"A S + 0"） ----------------
    char input[1000];          // 存储所有输入命令（避免多次读取）
    fgets(input, sizeof(input), stdin);  // 读取输入字符串（包含空格分隔的命令）

    // 分割输入：按空格和换行符分割成单个命令（如"A"、"S"、"+"）
    char* token = strtok(input, " \n");
    // 循环处理每个命令，直到无命令或退出程序
    while (token != NULL) {
        // ---------------- 5.5.1 处理退出命令（输入"0"） ----------------
        if (strcmp(token, "0") == 0) {
            printf("Program exited\n");  // 题目要求的退出提示
            break;                       // 终止循环，退出程序
        }

        // ---------------- 5.5.2 处理无效输入（非W/S/A/D/+/-/0） ----------------
        if (strcmp(token, "W") != 0 && strcmp(token, "S") != 0 &&
            strcmp(token, "A") != 0 && strcmp(token, "D") != 0 &&
            strcmp(token, "+") != 0 && strcmp(token, "-") != 0) {
            printf("Invalid input\n");   // 题目要求的无效输入提示
            token = strtok(NULL, " \n"); // 跳过当前无效命令，处理下一个
            continue;
        }

        // ---------------- 5.5.3 获取当前菜单状态（路径栈顶层） ----------------
        MenuItem* currentMenu = path[pathDepth - 1];  // 当前所在菜单（路径最后一层）
        int currentIndex = selectedIndices[pathDepth - 1];  // 当前选中项索引

        // ---------------- 5.5.4 处理导航/操作命令（按命令类型分支） ----------------
        // 1. W键：指针上移（循环，顶部上移到最底部）
        if (strcmp(token, "W") == 0) {
            // 取模运算实现循环：(当前索引-1 + 子项数) % 子项数
            // +子项数避免索引为负（如0-1=-1，加3后为2，%3仍为2，对应最底部）
            currentIndex = (currentIndex - 1 + currentMenu->data.submenu.childCount) % 
                          currentMenu->data.submenu.childCount;
            selectedIndices[pathDepth - 1] = currentIndex;  // 更新选中索引
        }
        // 2. S键：指针下移（循环，底部下移到最顶部）
        else if (strcmp(token, "S") == 0) {
            // 取模运算实现循环：(当前索引+1) % 子项数（如2+1=3，%3=0，对应最顶部）
            currentIndex = (currentIndex + 1) % currentMenu->data.submenu.childCount;
            selectedIndices[pathDepth - 1] = currentIndex;  // 更新选中索引
        }
        // 3. A键：进入子菜单/进编辑模式/执行功能（分模式处理）
        else if (strcmp(token, "A") == 0) {
            if (mode == NORMAL_MODE) {  // 普通模式：执行菜单项逻辑
                MenuItem* selectedItem = currentMenu->data.submenu.children[currentIndex];
                switch (selectedItem->type) {
                    case SUBMENU:  // 选中子菜单：进入下一级
                        path[pathDepth] = selectedItem;  // 子菜单入栈
                        selectedIndices[pathDepth] = 0;   // 子菜单初始选中第一个子项（索引0）
                        pathDepth++;                      // 路径深度+1（进入子层级）
                        break;
                    
                    case PARAMETER:  // 选中参数项：进入编辑模式
                        mode = CHANGE_MODE;  // 切换到编辑模式（题目要求）
                        break;
                    
                    case FUNCTION:  // 选中功能项：执行绑定的功能
                        if (selectedItem->data.func == LED_TEST) {
                            printf("LED OK\n");  // 题目要求：LED_TEST输出"LED OK"
                        } else if (selectedItem->data.func == SHOW_TRIANGLE) {
                            showTriangle();      // 执行显示三角形功能
                        }
                        break;
                }
            } else {  // 编辑模式：按A退出编辑模式（题目要求）
                mode = NORMAL_MODE;
            }
        }
        // 4. D键：返回上一级/退出编辑模式（分模式处理）
        else if (strcmp(token, "D") == 0) {
            if (mode == NORMAL_MODE) {  // 普通模式：返回上一级菜单
                if (pathDepth > 1) {    // 不是主菜单（主菜单深度1，无法返回）
                    pathDepth--;        // 路径深度-1（弹出当前菜单，回到上一级）
                }
            } else {  // 编辑模式：按D退出编辑模式（题目要求）
                mode = NORMAL_MODE;
            }
        }
        // 5. +键：参数值加1（仅编辑模式+选中参数项有效）
        else if (strcmp(token, "+") == 0) {
            if (mode == CHANGE_MODE) {  // 必须在编辑模式
                MenuItem* selectedItem = currentMenu->data.submenu.children[currentIndex];
                if (selectedItem->type == PARAMETER) {  // 必须是参数项
                    *(selectedItem->data.paramValue) += 1;  // 参数值+1（通过指针修改原始变量）
                } else {  // 选中非参数项，+键无效
                    printf("Invalid input\n");
                    token = strtok(NULL, " \n");
                    continue;
                }
            } else {  // 非编辑模式，+键无效
                printf("Invalid input\n");
                token = strtok(NULL, " \n");
                continue;
            }
        }
        // 6. -键：参数值减1（仅编辑模式+选中参数项有效）
        else if (strcmp(token, "-") == 0) {
            if (mode == CHANGE_MODE) {  // 必须在编辑模式
                MenuItem* selectedItem = currentMenu->data.submenu.children[currentIndex];
                if (selectedItem->type == PARAMETER) {  // 必须是参数项
                    *(selectedItem->data.paramValue) -= 1;  // 参数值-1（通过指针修改原始变量）
                } else {  // 选中非参数项，-键无效
                    printf("Invalid input\n");
                    token = strtok(NULL, " \n");
                    continue;
                }
            } else {  // 非编辑模式，-键无效
                printf("Invalid input\n");
                token = strtok(NULL, " \n");
                continue;
            }
        }

        // ---------------- 5.5.5 显示更新后的菜单（每次操作后刷新） ----------------
        displayMenu(path[pathDepth - 1], selectedIndices[pathDepth - 1], mode);

        // ---------------- 5.5.6 获取下一个命令（继续循环处理） ----------------
        token = strtok(NULL, " \n");
    }

    // ---------------- 5.6 释放菜单内存（程序结束前避免内存泄漏） ----------------
    freeMenu(mainMenu);  // 从根菜单开始递归释放所有层级的内存

    return 0;
}