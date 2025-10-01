## 题目描述
实现一个简化版菜单导航系统，仅支持菜单导航功能，具体要求如下：<br/>
### 菜单结构：
主菜单（Main Menu）包含 3 个子菜单：<br/>
LED Control<br/>
Image<br/>
PID<br/>
LED Control 菜单包含 2 个选项：<br/>
LED On<br/>
LED Off<br/>
Image 菜单包含 1 个选项：<br/>
Show Image<br/>
PID 菜单包含 3 个选项：<br/>
Set KP<br/>
Set KI<br/>
Set KD<br/>
### 操作控制：
'W'：指针上移（循环，如顶部项上移会到最底部）<br/>
'S'：指针下移（循环，如底部项下移会到最顶部）<br/>
'A'：进入选中的子菜单（若当前为最底层菜单项，按 A 无实质操作，仅刷新显示）<br/>
'D'：返回上一级菜单（主菜单按 D 无实质操作，仅刷新显示）<br/>
'0'：退出程序<br/>
### 显示要求：
程序启动后立即显示主菜单初始状态<br/>
每次操作后更新并显示菜单状态<br/>
固定显示 "[normal mode]"<br/>
菜单标题格式："=== 菜单名称 ==="<br/>
菜单项中，选中项前显示 "->"，未选中项前显示 " "（三个空格）<br/>

初始状态：主菜单（Main Menu），指针指向第一个选项 "LED Control"。<br/>

## 输入格式
每次输入一个字符，有效输入为 'W'、'S'、'A'、'D'、'0'

## 输出格式
正常显示：<br/>
第一行："[normal mode]"<br/>
第二行：菜单标题，格式为 "=== 菜单名称 ==="<br/>
后续行：菜单项，选中项前显示 "->"，未选中项前显示 " "<br/>
特殊输出：<br/>
输入无效字符时，输出 "Invalid input"<br/>
退出程序时，输出 "Program exited"<br/>

<h2>样例</h2>
<pre><code class="language-input1">A S S D S S A D S S A D 0</code></pre><pre><code class="language-output1">
[normal mode]
=== Main Menu ===
-> LED Control
   Image
   PID
[normal mode]
=== LED Control ===
-> LED On
   LED Off
[normal mode]
=== LED Control ===
   LED On
-> LED Off
[normal mode]
=== LED Control ===
-> LED On
   LED Off
[normal mode]
=== Main Menu ===
-> LED Control
   Image
   PID
[normal mode]
=== Main Menu ===
   LED Control
-> Image
   PID
[normal mode]
=== Main Menu ===
   LED Control
   Image
-> PID
[normal mode]
=== PID ===
-> Set KP
   Set KI
   Set KD
[normal mode]
=== Main Menu ===
   LED Control
   Image
-> PID
[normal mode]
=== Main Menu ===
-> LED Control
   Image
   PID
[normal mode]
=== Main Menu ===
   LED Control
-> Image
   PID
[normal mode]
=== Image ===
-> Show Image
[normal mode]
=== Main Menu ===
   LED Control
-> Image
   PID
Program exited</code></pre>