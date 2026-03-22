#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 200
#define WORD_LEN  50
#define MEAN_LEN  100

// ===== 数据结构 =====
typedef struct {
    char word[WORD_LEN];
    char meaning[MEAN_LEN];
    int  review_count;
    int  correct_count;
} Word;

// ===== 全局变量 =====
Word words[MAX_WORDS];
int  word_count = 0;

// ===== 函数声明 =====
void save_words();
void load_words();
void add_word();
void list_words();
void quiz_mode();
void get_ai_hint(char *word);
int  calc_priority(Word w);
void show_menu();

// ===== 主程序 =====
int main() {
    system("chcp 65001>nul");
    srand(time(NULL));
    load_words();

    printf("\n== AI 智能单词记忆助手 ==\n");
    printf("当前词库：%d 个单词\n", word_count);

    int choice;
    while (1) {
        show_menu();
        printf("请选择功能：");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: add_word();   break;
            case 2: list_words(); break;
            case 3: quiz_mode();  break;
            case 4:
                save_words();
                printf("\n已保存，再见！\n\n");
                return 0;
            default:
                printf("无效选项，请重新输入\n");
        }
    }
}

// ===== 菜单 =====
void show_menu() {
    printf("\n--------------------\n");
    printf("  1. 添加单词\n");
    printf("  2. 查看词库\n");
    printf("  3. 开始测验\n");
    printf("  4. 保存并退出\n");
    printf("--------------------\n");
}

// ===== 添加单词 =====
void add_word() {
    if (word_count >= MAX_WORDS) {
        printf("词库已满！\n");
        return;
    }

    printf("\n请输入单词：");
    scanf("%s", words[word_count].word);
    getchar();

    printf("请输入中文释义：");
    fgets(words[word_count].meaning, MEAN_LEN, stdin);
    words[word_count].meaning[strcspn(words[word_count].meaning, "\n")] = 0;

    words[word_count].review_count  = 0;
    words[word_count].correct_count = 0;
    word_count++;

    printf("添加成功！\n");
    save_words();
}

// ===== 查看词库 =====
void list_words() {
    if (word_count == 0) {
        printf("\n词库为空，请先添加单词！\n");
        return;
    }

    printf("\n%-5s %-15s %-20s %-10s\n", "序号", "单词", "释义", "正确率");
    printf("------------------------------------------\n");

    for (int i = 0; i < word_count; i++) {
        int rate = 0;
        if (words[i].review_count > 0) {
            rate = words[i].correct_count * 100 / words[i].review_count;
        }
        printf("%-5d %-15s %-20s %d%%\n",
               i + 1,
               words[i].word,
               words[i].meaning,
               rate);
    }
}

// ===== 计算优先级 =====
int calc_priority(Word w) {
    if (w.review_count == 0) return 100;
    return 100 - (w.correct_count * 100 / w.review_count);
}

// ===== 调用 AI =====
void get_ai_hint(char *word) {
    char command[200];
    printf("\nAI 正在生成记忆提示...\n\n");
    sprintf(command, "python E:\\word-memory\\bridge.py %s", word);
    system(command);
    printf("\n");
}

// ===== 测验模式 =====
void quiz_mode() {
    if (word_count == 0) {
        printf("\n词库为空，请先添加单词！\n");
        return;
    }

    int best_idx = 0;
    int best_priority = -1;
    for (int i = 0; i < word_count; i++) {
        int p = calc_priority(words[i]);
        if (p > best_priority) {
            best_priority = p;
            best_idx = i;
        }
    }

    Word *w = &words[best_idx];

    printf("\n--------------------\n");
    printf("请翻译这个单词：\n\n");
    printf("    >> %s\n\n", w->word);
    printf("按 Enter 键查看答案...");
    getchar();

    printf("答案：%s\n", w->meaning);

    printf("\n你答对了吗？(1=对 / 0=错)：");
    int ans;
    scanf("%d", &ans);
    getchar();

    w->review_count++;
    if (ans == 1) {
        w->correct_count++;
        printf("太棒了！\n");
    } else {
        printf("没关系，AI 来帮你记住它！\n");
        get_ai_hint(w->word);
    }

    save_words();

    int rate = w->correct_count * 100 / w->review_count;
    printf("「%s」当前正确率：%d%% (%d/%d)\n",
           w->word, rate, w->correct_count, w->review_count);

    printf("\n继续下一个？(1=是 / 0=返回菜单)：");
    int cont;
    scanf("%d", &cont);
    getchar();
    if (cont == 1) quiz_mode();
}

// ===== 保存词库 =====
void save_words() {
    FILE *f = fopen("E:\\word-memory\\words.dat", "wb");
    if (!f) {
        printf("保存失败！\n");
        return;
    }
    fwrite(&word_count, sizeof(int), 1, f);
    fwrite(words, sizeof(Word), word_count, f);
    fclose(f);
}

// ===== 加载词库 =====
void load_words() {
    FILE *f = fopen("E:\\word-memory\\words.dat", "rb");
    if (!f) return;
    fread(&word_count, sizeof(int), 1, f);
    fread(words, sizeof(Word), word_count, f);
    fclose(f);
}
