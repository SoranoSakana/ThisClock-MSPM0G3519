#include "ti_msp_dl_config.h"
#include "keyboard.h"
#include "delay.h"

int HPin[4] = {Keyboard_H1_PIN, Keyboard_H2_PIN, Keyboard_H3_PIN, Keyboard_H4_PIN};
int VPin[4] = {Keyboard_V1_PIN, Keyboard_V2_PIN, Keyboard_V3_PIN, Keyboard_V4_PIN};
char KeyValue[16] = {
    '1', '2', '3', 'A',
    '4', '5', '6', 'B',
    '7', '8', '9', 'C',
    '*', '0', '#', 'D'};

int key_valid = 0;

/* 拉低指定行，其他行拉高 */
void Lower_Row(int row)
{
    for (int i = 0; i < 4; i++)
        if (i == row)
            DL_GPIO_clearPins(Keyboard_PORT, HPin[i]); // 拉低当前行
        else
            DL_GPIO_setPins(Keyboard_PORT, HPin[i]); // 其他行拉高
}

/* 拉低所有行 */
void Lower_All_Rows(void)
{
    for (int i = 0; i < 4; i++)
        DL_GPIO_clearPins(Keyboard_PORT, HPin[i]);
}

/* 恢复所有行拉高 */
void Restore_Rows(void)
{
    for (int i = 0; i < 4; i++)
        DL_GPIO_setPins(Keyboard_PORT, HPin[i]);
}

/* 读取拉低的列 */ 
int Get_Columns(void)
{
    int col = -1;
    for (int i = 0; i < 4; i++)
        if (DL_GPIO_readPins(Keyboard_PORT, VPin[i]) == 0) // 检测到按下
        {
            col = i;
            break;
        }
    return col;
}

/* 读取指定单列 */
int Read_Column(int col)
{
    if (col >= 0 && col < 4)
        return DL_GPIO_readPins(Keyboard_PORT, VPin[col]);
    else
        return -1;
}

/* 获取按键值，未按下返回0 */
char Get_Key(int row, int col)
{
    if (row >= 0 && row < 4 && col >= 0 && col < 4)
        return KeyValue[row * 4 + col];
    else
        return 0;
}

/* 根据按键值获取键索引 */
int Get_Idx(char key)
{
	for (int i = 0; i < 16; i++)
    {
        if(key == KeyValue[i])
        return i;
    }
		return -1;
}

/* 键盘扫描函数，返回按下的键值，未按下返回0 */
char Scan_Keyboard(void)
{
    char key = 0;
    for (int row = 0; row < 4; row++)
    {
        Lower_Row(row);          // 拉低当前行
        int col = Get_Columns(); // 读取列状态
        if (col != -1)
        {
            key = Get_Key(row, col); // 获取按键值
            return key;              // 退出扫描
        }
    }
    Restore_Rows(); // 恢复所有行拉高
    return key;
}

/* 判断UserKey是否按下 */
int UserKey_Valid(void)
{
    return (DL_GPIO_readPins(KeyUser_PORT, KeyUser_User_PIN) == 0);
}

/***** 使用中断时的处理函数 *****/

/* 按键有效时处理函数*/
void Keyboard()
{
    LED_On(3);
    if (!key_valid)
        return;
    LED_On(2);
    //扫描矩阵键盘，获取按下的键值
    char key = Scan_Keyboard();
    Lower_All_Rows();
    KeyHandler(key);

    key_valid = 0; // 清除按键有效标志

    // 清除按键中断挂起
    DL_GPIO_clearInterruptStatus(Keyboard_PORT, KeyUser_User_PIN | VPin[0] | VPin[1] | VPin[2] | VPin[3]);

    // 重新启用按键中断
    DL_GPIO_enableInterrupt(Keyboard_PORT, KeyUser_User_PIN | VPin[0] | VPin[1] | VPin[2] | VPin[3]);
}

/* 针对按键有效时的具体操作 */
__WEAK void KeyHandler(char key_value) { return; }
