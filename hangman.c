#include<stdio.h>
#include <time.h>
#include<string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
/*猜字游戏程序的逻辑是：玩家需通过逐字母猜测来解密一个秘密单词。玩家在用尽所有错误猜测次数前，若能正确猜出单词中所有字母，则获胜。
程序通过记录以下信息实现运作：

秘密单词
已猜中的字母
错误猜测次数
在每次游戏循环迭代中，程序会显示当前猜测状态并要求玩家猜一个字母。程序随后检查该字母是否已被猜中：
若已被猜中，则提示玩家重新猜测；若未被猜中，则检查该字母是否存在于秘密单词中。若存在，则将该字母加入当前猜测单词；若不存在，则增加错误猜测次数计数器。
游戏循环持续进行，直至玩家猜中秘密单词或用尽猜测次数。若玩家猜中秘密单词，程序将显示祝贺信息并结束游戏；若玩家用尽猜测次数，程序将显示秘密单词并结束游戏。
以下是更简洁的逻辑说明：*/

#define MAXLENGTH 40
typedef struct 
{
    char word[MAXLENGTH];
    char  hint[MAXLENGTH];
}WordwithHint;
int times=0;
bool letterUsed[26]={false};
const char* hangmanParts[]
        = { "     _________",    "    |         |",
            "    |         O",   "    |        /|\\",
            "    |        / \\", "    |" };
void drawHangman(int tries)
{
    
    printf("\n");
    for (int i = 0; i <= tries; i++) {
        printf("%s\n", hangmanParts[i]);
    }
}

void getGuess(char *ch){
    while(1){
    printf("输入一个猜测的字母\n");
    scanf("%c",ch);
    getchar();

    if((*ch >= 'A' && *ch <= 'Z') || (*ch >= 'a' && *ch <= 'z')){
        *ch=tolower(*ch);
        break;
    }else printf("请输入字母好吗亲,重新输入\n");
    
    }
}
void display(int *isGuessed, int len,char *ans,char lines[2][len+1]){

    for (int i = 0; i < len; i++)
    {
        if (isGuessed[i]) {
            lines[0][i] = ans[i];   // 已猜对 → 显示原字母
        }
    }
    printf("%s\n", lines[0]);
    printf("%s\n", lines[1]);
}   
void check(int *isGuessed,char ch,char *ans,int len){
    // 1. 先检查是否已猜过
    if (letterUsed[ch - 'a']) {
        printf("已经用过了\n");
        return;
    }

    // 2. 遍历所有位置，标记所有匹配的
    bool found = false;
    for (int j = 0; j < len; j++) {
        if (ch == ans[j]) {
            isGuessed[j] = 1;
            found = true;  // 至少找到一个
        }
    }

    // 3. 标记为已猜（无论对错）
    letterUsed[ch - 'a'] = true;

    // 4. 统一输出结果
    if (found) {
        printf("猜对了\n");
    } else {
        times++;
        printf("猜错了，猜测次数减一\n");
    }
}

bool isAllGuessed(int *isGuessed, int len) {
    for (int i = 0; i < len; i++) {
        if (!isGuessed[i]) return false;
    }
    return true;
}

int main(){
    int guessed=0;
    char ch=' ';//用户输入
    WordwithHint w[]={
    {"geeksforgeeks", "Computer coding" },
            { "elephant", "A large mammal with a trunk" },
            { "pizza", "A popular Italian dish" },
            { "beach", "Sandy shore by the sea" },
    };
    srand((unsigned)time(NULL));
    int rrr=rand()%4;
    char *ans=w[rrr].word;
    int len=strlen(ans);
    int isGuessed[len];
    memset(isGuessed, 0, sizeof(isGuessed));
    char lines[2][len+1];
    // 应该改为：
    memset(lines[0], ' ', len);  // 只初始化前len个字符
    lines[0][len] = '\0';        // 手动添加终止符

    memset(lines[1], '-', len);
    lines[1][len] = '\0';
    char *h=w[rrr].hint;
    printf("%s\n",h);
    while (times<6&&!guessed)
    {
        drawHangman(times);
        display(isGuessed,len,ans,lines);
        if(isAllGuessed(isGuessed,len)&&times<6){
            printf("猜完了，成功！\n");
            guessed=1;
            break;
        }
        
        getGuess(&ch);
        check(isGuessed,ch,ans,len);

        if (times==6)
        {
            printf("秘密单词是：%s。你失败了不好意思\n",ans);
        }
    }
    return 0;
}
