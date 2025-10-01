// 引入标准库：stdio用于输入输出，stdlib用于内存分配/释放，string用于字符串处理
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --------------- 1. 菜单数据结构定义 ---------------
// 定义菜单项结构体：描述单个菜单的基本信息（名称、子菜单、子菜单数量）
typedef struct MenuItem {
    char* name;               // 菜单名称（如"Main Menu"、"LED Control"）
    struct MenuItem** children; // 子菜单数组指针（存储当前菜单的所有子菜单）
    int childCount;           // 子菜单数量（标记当前菜单有多少个子项）
} MenuItem;

// --------------- 2. 菜单工具函数 ---------------
/**
 * 创建单个菜单项
 * @param name 菜单项名称（字符串）
 * @return 指向新创建菜单项的指针（动态分配内存）
 */
MenuItem* createMenuItem(const char* name) {
    // 1. 为菜单项结构体分配内存
    MenuItem* item = (MenuItem*)malloc(sizeof(MenuItem));
    // 2. 为菜单名称分配内存（+1是为了存储字符串结束符'\0'）
    item->name = (char*)malloc(strlen(name) + 1);
    // 3. 复制菜单名称到分配的内存中
    strcpy(item->name, name);
    // 4. 初始化子菜单：初始无子女，指针为NULL，数量为0
    item->children = NULL;
    item->childCount = 0;
    // 5. 返回创建好的菜单项
    return item;
}

/**
 * 为父菜单项添加子菜单
 * @param parent 父菜单项（要添加子项的菜单）
 * @param child 子菜单项（被添加的子菜单）
 */
void addChild(MenuItem* parent, MenuItem* child) {
    // 1. 父菜单的子项数量+1（新增一个子菜单）
    parent->childCount++;
    // 2. 重新分配子菜单数组内存：扩展为新的子项数量（动态调整数组大小）
    parent->children = (MenuItem**)realloc(
        parent->children, 
        parent->childCount * sizeof(MenuItem*)  // 新内存大小 = 子项数 * 指针大小
    );
    // 3. 将新子菜单添加到数组的最后一位（索引=子项数-1）
    parent->children[parent->childCount - 1] = child;
}

/**
 * 显示当前菜单状态
 * @param currentMenu 当前要显示的菜单
 * @param selectedIndex 当前选中的子菜单项索引（从0开始）
 */
void displayMenu(MenuItem* currentMenu, int selectedIndex) {
    // 1. 显示菜单模式（题目要求固定显示"[normal mode]"）
    printf("[normal mode]\n");
    // 2. 显示菜单标题（格式：=== 菜单名称 ===）
    printf("=== %s ===\n", currentMenu->name);
    
    // 3. 循环显示当前菜单的所有子项
    for (int i = 0; i < currentMenu->childCount; i++) {
        if (i == selectedIndex) {  // 选中项：前缀显示"->"
            printf("-> %s\n", currentMenu->children[i]->name);
        } else {                    // 未选中项：前缀显示三个空格
            printf("   %s\n", currentMenu->children[i]->name);
        }
    }
}

/**
 * 递归释放菜单内存（避免内存泄漏）
 * @param menu 要释放的菜单（从根菜单开始释放）
 */
void freeMenu(MenuItem* menu) {
    // 递归终止条件：如果菜单为空，直接返回
    if (menu == NULL) return;
    
    // 1. 先递归释放所有子菜单（子菜单可能还有子项，需从底层往上释放）
    for (int i = 0; i < menu->childCount; i++) {
        freeMenu(menu->children[i]);
    }
    
    // 2. 释放当前菜单的子菜单数组内存
    free(menu->children);
    // 3. 释放当前菜单的名称内存
    free(menu->name);
    // 4. 释放当前菜单结构体内存
    free(menu);
}

// --------------- 3. 主函数（核心逻辑） ---------------
int main() {
    // ---------------- 3.1 构建菜单结构（按题目要求创建层级） ----------------
    // 1. 创建根菜单：主菜单（Main Menu）
    MenuItem* mainMenu = createMenuItem("Main Menu");
    
    // 2. 创建子菜单1：LED Control（包含2个子项：LED On、LED Off）
    MenuItem* ledControl = createMenuItem("LED Control");
    addChild(ledControl, createMenuItem("LED On"));    // 给LED Control加子项1
    addChild(ledControl, createMenuItem("LED Off"));   // 给LED Control加子项2
    
    // 3. 创建子菜单2：Image（包含1个子项：Show Image）
    MenuItem* image = createMenuItem("Image");
    addChild(image, createMenuItem("Show Image"));     // 给Image加子项
    
    // 4. 创建子菜单3：PID（包含3个子项：Set KP、Set KI、Set KD）
    MenuItem* pid = createMenuItem("PID");
    addChild(pid, createMenuItem("Set KP"));           // 给PID加子项1
    addChild(pid, createMenuItem("Set KI"));           // 给PID加子项2
    addChild(pid, createMenuItem("Set KD"));           // 给PID加子项3
    
    // 5. 将3个子菜单（LED Control、Image、PID）添加到主菜单
    addChild(mainMenu, ledControl);
    addChild(mainMenu, image);
    addChild(mainMenu, pid);

    // ---------------- 3.2 初始化导航状态（跟踪当前菜单位置和选中项） ----------------
    MenuItem* path[10];        // 导航路径栈：存储从根菜单到当前菜单的路径（最多10级）
    int selectedIndices[10];   // 选中索引栈：存储每个菜单层级的当前选中项索引
    int pathDepth = 0;         // 导航路径深度：初始为0（未进入任何菜单）
    
    // 初始状态：进入主菜单，选中第一个子项（LED Control）
    path[pathDepth] = mainMenu;          // 路径第0层是主菜单
    selectedIndices[pathDepth] = 0;      // 主菜单初始选中索引0（第一个子项）
    pathDepth++;                         // 路径深度+1（当前在主菜单层级）

    // ---------------- 3.3 显示初始菜单（程序启动后立即显示） ----------------
    displayMenu(path[pathDepth - 1], selectedIndices[pathDepth - 1]);
    // 注：pathDepth-1 是当前菜单在路径栈中的索引（因为depth已+1）

    // ---------------- 3.4 读取用户输入（处理批量命令） ----------------
    char input[1000];          // 存储用户输入的所有命令（如"A S S D 0"）
    fgets(input, sizeof(input), stdin);  // 读取输入字符串（包含所有命令）

    // 分割输入字符串：按空格和换行符分割成单个命令（如"A"、"S"、"0"）
    char* token = strtok(input, " \n");
    // 循环处理每个命令，直到无命令或退出
    while (token != NULL) {
        // ---------------- 3.4.1 处理退出命令（0） ----------------
        if (strcmp(token, "0") == 0) {
            printf("Program exited\n");  // 题目要求的退出提示
            break;                       // 终止循环，退出程序
        }

        // ---------------- 3.4.2 处理无效输入（非W/S/A/D/0） ----------------
        if (strcmp(token, "W") != 0 && strcmp(token, "S") != 0 &&
            strcmp(token, "A") != 0 && strcmp(token, "D") != 0) {
            printf("Invalid input\n");   // 题目要求的无效输入提示
            token = strtok(NULL, " \n"); // 获取下一个命令
            continue;                    // 跳过后续逻辑，处理下一个命令
        }

        // ---------------- 3.4.3 获取当前菜单状态（路径栈的顶层） ----------------
        MenuItem* currentMenu = path[pathDepth - 1];  // 当前菜单（路径最后一层）
        int currentIndex = selectedIndices[pathDepth - 1];  // 当前选中索引

        // ---------------- 3.4.4 处理导航命令（W/S/A/D） ----------------
        // 1. W键：指针上移（循环，顶部上移到最底部）
        if (strcmp(token, "W") == 0) {
            // 取模运算实现循环：(当前索引-1 + 子项数) % 子项数
            // +子项数是为了避免索引为负（如0-1=-1，加3后为2，%3仍为2）
            currentIndex = (currentIndex - 1 + currentMenu->childCount) % currentMenu->childCount;
            selectedIndices[pathDepth - 1] = currentIndex;  // 更新选中索引
        }
        // 2. S键：指针下移（循环，底部下移到最顶部）
        else if (strcmp(token, "S") == 0) {
            // 取模运算实现循环：(当前索引+1) % 子项数（如2+1=3，%3为0）
            currentIndex = (currentIndex + 1) % currentMenu->childCount;
            selectedIndices[pathDepth - 1] = currentIndex;  // 更新选中索引
        }
        // 3. A键：进入选中的子菜单（无论子菜单是否有下一级，均进入）
        else if (strcmp(token, "A") == 0) {
            // 只有当前菜单有子项时，才进入（避免无子女菜单报错）
            if (currentMenu->childCount > 0) {
                MenuItem* selectedChild = currentMenu->children[currentIndex];  // 选中的子菜单
                path[pathDepth] = selectedChild;  // 子菜单入栈（路径加一层）
                selectedIndices[pathDepth] = 0;   // 子菜单初始选中第一个子项（索引0）
                pathDepth++;                      // 路径深度+1（进入子菜单层级）
            }
        }
        // 4. D键：返回上一级菜单（主菜单按D无操作）
        else if (strcmp(token, "D") == 0) {
            // 路径深度>1说明不是主菜单（主菜单深度为1），可返回
            if (pathDepth > 1) {
                pathDepth--;  // 路径深度-1（弹出当前菜单，回到上一级）
            }
        }

        // ---------------- 3.4.5 显示更新后的菜单（每次操作后刷新） ----------------
        displayMenu(path[pathDepth - 1], selectedIndices[pathDepth - 1]);

        // ---------------- 3.4.6 获取下一个命令 ----------------
        token = strtok(NULL, " \n");
    }

    // ---------------- 3.5 释放菜单内存（程序结束前避免内存泄漏） ----------------
    freeMenu(mainMenu);  // 从根菜单开始递归释放所有内存

    return 0;
}