#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <windows.h>
#pragma execution_character_set("utf-8")
using namespace std;

const int MAX_TEXT = 600;
const int MAX_WORDS = 50;
const int MAX_LEN = 11;

int my_len(const char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

bool is_upper(char c) { return c >= 'A' && c <= 'Z'; }
bool is_lower(char c) { return c >= 'a' && c <= 'z'; }
bool is_letter(char c) { return is_upper(c) || is_lower(c); }
bool is_digit(char c) { return c >= '0' && c <= '9'; }
bool is_word_char(char c) { return is_letter(c) || is_digit(c); }
bool is_punct(char c) { return c == '.' || c == ',' || c == '!' || c == '?' || c == ';' || c == ':'; }

char to_upper(char c) {
    if (is_lower(c)) return (char)(c - 32);
    return c;
}

char to_lower(char c) {
    if (is_upper(c)) return (char)(c + 32);
    return c;
}

void read_line(char buf[], int size) {
    cin.getline(buf, size);
}

int read_int() {
    char buf[32];
    read_line(buf, 32);
    int v = 0;
    for (int i = 0; buf[i] != '\0'; i++) {
        if (is_digit(buf[i])) v = v * 10 + (buf[i] - '0');
    }
    return v;
}

void edit_text(const char in[], char out[]) {
    int i = 0;
    int j = 0;
    while (in[i] != '\0') {
        char c = in[i];
        if (c == ' ') {
            if (j > 0 && out[j - 1] != ' ') out[j++] = ' ';
            i++;
        }
        else if (is_punct(c)) {
            if (j > 0 && out[j - 1] == ' ') j--;
            if (c == '.' && in[i + 1] == '.' && in[i + 2] == '.') {
                out[j++] = '.';
                out[j++] = '.';
                out[j++] = '.';
                i += 3;
                while (is_punct(in[i])) i++;
            }
            else {
                if (j == 0 || !is_punct(out[j - 1])) out[j++] = c;
                i++;
            }
        }
        else {
            out[j++] = c;
            i++;
        }
    }
    if (j > 0 && out[j - 1] == ' ') j--;
    out[j] = '\0';
}

void fix_case(char s[]) {
    bool start = true;
    for (int i = 0; s[i] != '\0'; i++) {
        if (is_word_char(s[i])) {
            if (start) s[i] = to_upper(s[i]);
            else s[i] = to_lower(s[i]);
            start = false;
        }
        else {
            start = true;
        }
    }
}

int split_words(const char s[], char words[][MAX_LEN]) {
    int n = 0;
    int i = 0;
    while (s[i] != '\0' && n < MAX_WORDS) {
        if (is_word_char(s[i])) {
            int k = 0;
            while (is_word_char(s[i])) {
                if (k < MAX_LEN - 1) words[n][k++] = s[i];
                i++;
            }
            words[n][k] = '\0';
            n++;
        }
        else {
            i++;
        }
    }
    return n;
}

void copy_word(const char src[], char dst[]) {
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

void swap_words(char a[], char b[]) {
    char tmp[MAX_LEN];
    copy_word(a, tmp);
    copy_word(b, a);
    copy_word(tmp, b);
}

bool same_word(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

bool is_less(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return a[i] < b[i];
        i++;
    }
    return a[i] == '\0' && b[i] != '\0';
}

bool has_digit(const char w[]) {
    for (int i = 0; w[i] != '\0'; i++) {
        if (is_digit(w[i])) return true;
    }
    return false;
}

bool all_letters(const char w[]) {
    for (int i = 0; w[i] != '\0'; i++) {
        if (!is_letter(w[i])) return false;
    }
    return true;
}

bool all_digits(const char w[]) {
    for (int i = 0; w[i] != '\0'; i++) {
        if (!is_digit(w[i])) return false;
    }
    return true;
}

bool has_repeated_letter(const char w[]) {
    for (int i = 0; w[i] != '\0'; i++) {
        for (int j = i + 1; w[j] != '\0'; j++) {
            if (is_letter(w[i]) && to_lower(w[i]) == to_lower(w[j])) return true;
        }
    }
    return false;
}

bool first_repeats(const char w[]) {
    char first = to_lower(w[0]);
    for (int j = 1; w[j] != '\0'; j++) {
        if (to_lower(w[j]) == first) return true;
    }
    return false;
}

bool in_set(char c, const char set[]) {
    for (int i = 0; set[i] != '\0'; i++) {
        if (set[i] == c) return true;
    }
    return false;
}

void print_words(char words[][MAX_LEN], int n) {
    for (int i = 0; i < n; i++) cout << words[i] << ' ';
    cout << endl;
}

void sort_words(char words[][MAX_LEN], int n) {
    char copy[MAX_WORDS][MAX_LEN];
    for (int i = 0; i < n; i++) copy_word(words[i], copy[i]);
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (is_less(copy[j + 1], copy[j])) swap_words(copy[j], copy[j + 1]);
        }
    }
    print_words(copy, n);
}

void select_menu(char words[][MAX_LEN], int n) {
    cout << "1-обратный 2-алфавитный 3-без цифр 4-одинаковые буквы ";
    cout << "5-первая буква повторяется 6-группы: ";
    int k = read_int();
    if (k == 1) {
        for (int i = n - 1; i >= 0; i--) cout << words[i] << ' ';
        cout << endl;
    }
    else if (k == 2) {
        sort_words(words, n);
    }
    else if (k == 3) {
        for (int i = 0; i < n; i++) if (!has_digit(words[i])) cout << words[i] << ' ';
        cout << endl;
    }
    else if (k == 4) {
        for (int i = 0; i < n; i++) if (has_repeated_letter(words[i])) cout << words[i] << ' ';
        cout << endl;
    }
    else if (k == 5) {
        for (int i = 0; i < n; i++) if (first_repeats(words[i])) cout << words[i] << ' ';
        cout << endl;
    }
    else if (k == 6) {
        cout << "Только буквы: ";
        for (int i = 0; i < n; i++) if (all_letters(words[i])) cout << words[i] << ' ';
        cout << endl;
        cout << "Только цифры: ";
        for (int i = 0; i < n; i++) if (all_digits(words[i])) cout << words[i] << ' ';
        cout << endl;
        cout << "Буквы и цифры: ";
        for (int i = 0; i < n; i++) if (!all_letters(words[i]) && !all_digits(words[i])) cout << words[i] << ' ';
        cout << endl;
    }
    else {
        cout << "Нет такого пункта." << endl;
    }
}

void transform_menu(char words[][MAX_LEN], int n) {
    cout << "1-первая буква прописная 2-длина 3-удалить символы 4-цифры в буквы ";
    cout << "5-цифры в конец 6-вертикально 7-колонками: ";
    int k = read_int();
    if (k == 1) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; words[i][j] != '\0'; j++) {
                if (j == 0) cout << to_upper(words[i][j]);
                else cout << words[i][j];
            }
            cout << ' ';
        }
        cout << endl;
    }
    else if (k == 2) {
        for (int i = 0; i < n; i++) cout << words[i] << " - " << my_len(words[i]) << endl;
    }
    else if (k == 3) {
        char set[MAX_LEN];
        cout << "Какие символы удалить (без пробелов): ";
        read_line(set, MAX_LEN);
        for (int i = 0; i < n; i++) {
            for (int j = 0; words[i][j] != '\0'; j++) {
                if (!in_set(words[i][j], set)) cout << words[i][j];
            }
            cout << ' ';
        }
        cout << endl;
    }
    else if (k == 4) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; words[i][j] != '\0'; j++) {
                char c = words[i][j];
                if (c >= '1' && c <= '9') cout << (char)('a' + (c - '1'));
                else cout << c;
            }
            cout << ' ';
        }
        cout << endl;
    }
    else if (k == 5) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; words[i][j] != '\0'; j++) if (!is_digit(words[i][j])) cout << words[i][j];
            for (int j = 0; words[i][j] != '\0'; j++) if (is_digit(words[i][j])) cout << words[i][j];
            cout << ' ';
        }
        cout << endl;
    }
    else if (k == 6) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; words[i][j] != '\0'; j++) cout << words[i][j] << endl;
            cout << endl;
        }
    }
    else if (k == 7) {
        int width = 0;
        for (int i = 0; i < n; i++) if (my_len(words[i]) > width) width = my_len(words[i]);
        int cols = 3;
        if (n <= 6) cols = 2;
        for (int i = 0; i < n; i++) {
            for (int p = my_len(words[i]); p < width; p++) cout << ' ';
            cout << words[i] << "   ";
            if (i % cols == cols - 1 || i == n - 1) cout << endl;
        }
        cout << endl;
    }
    else {
        cout << "Нет такого пункта." << endl;
    }
}

void unique_words(char words[][MAX_LEN], int n) {
    for (int i = 0; i < n; i++) {
        bool seen = false;
        for (int j = 0; j < i; j++) {
            if (same_word(words[j], words[i])) seen = true;
        }
        if (!seen) cout << words[i] << ' ';
    }
    cout << endl;
}

int naive_search(const char t[], int n, const char p[], int m, int pos[]) {
    int cnt = 0;
    for (int i = 0; i + m <= n; i++) {
        int j = 0;
        while (j < m && t[i + j] == p[j]) j++;
        if (j == m) pos[cnt++] = i;
    }
    return cnt;
}

int kmp_search(const char t[], int n, const char p[], int m, int pos[]) {
    int pi[MAX_TEXT];
    pi[0] = 0;
    int k = 0;
    for (int i = 1; i < m; i++) {
        while (k > 0 && p[i] != p[k]) k = pi[k - 1];
        if (p[i] == p[k]) k++;
        pi[i] = k;
    }
    int cnt = 0;
    k = 0;
    for (int i = 0; i < n; i++) {
        while (k > 0 && t[i] != p[k]) k = pi[k - 1];
        if (t[i] == p[k]) k++;
        if (k == m) {
            pos[cnt++] = i - m + 1;
            k = pi[k - 1];
        }
    }
    return cnt;
}

int boyer_moore_search(const char t[], int n, const char p[], int m, int pos[]) {
    int last[256];
    for (int c = 0; c < 256; c++) last[c] = -1;
    for (int i = 0; i < m; i++) last[(unsigned char)p[i]] = i;
    int cnt = 0;
    int s = 0;
    while (s + m <= n) {
        int j = m - 1;
        while (j >= 0 && p[j] == t[s + j]) j--;
        if (j < 0) {
            pos[cnt++] = s;
            if (s + m < n) s += m - last[(unsigned char)t[s + m]];
            else s += 1;
        }
        else {
            int shift = j - last[(unsigned char)t[s + j]];
            if (shift < 1) shift = 1;
            s += shift;
        }
    }
    return cnt;
}

void print_positions(const char name[], int cnt, const int pos[]) {
    cout << name << ": найдено " << cnt << ", позиции:";
    for (int i = 0; i < cnt; i++) cout << ' ' << pos[i];
    cout << endl;
}

bool same_positions(const int a[], int ca, const int b[], int cb) {
    if (ca != cb) return false;
    for (int i = 0; i < ca; i++) {
        if (a[i] != b[i]) return false;
    }
    return true;
}

void search_menu(const char text[]) {
    char pat[MAX_TEXT];
    cout << "Введите подстроку: ";
    read_line(pat, MAX_TEXT);
    int n = my_len(text);
    int m = my_len(pat);
    if (m == 0 || m > n) {
        cout << "Неверная подстрока." << endl;
        return;
    }
    int pos1[MAX_TEXT];
    int pos2[MAX_TEXT];
    int pos3[MAX_TEXT];
    int c1 = naive_search(text, n, pat, m, pos1);
    int c2 = kmp_search(text, n, pat, m, pos2);
    int c3 = boyer_moore_search(text, n, pat, m, pos3);
    print_positions("Линейный", c1, pos1);
    print_positions("КМП", c2, pos2);
    print_positions("Бойер-Мур", c3, pos3);
    cout << "Результаты совпадают: ";
    if (same_positions(pos1, c1, pos2, c2) && same_positions(pos1, c1, pos3, c3)) cout << "да" << endl;
    else cout << "нет" << endl;
}

double measure(int algo, const char t[], int n, const char p[], int m, int pos[], int reps) {
    clock_t start = clock();
    for (int r = 0; r < reps; r++) {
        if (algo == 1) naive_search(t, n, p, m, pos);
        else if (algo == 2) kmp_search(t, n, p, m, pos);
        else boyer_moore_search(t, n, p, m, pos);
    }
    clock_t finish = clock();
    double total_ms = (double)(finish - start) * 1000.0 / CLOCKS_PER_SEC;
    return total_ms * 1000.0 / reps;
}

void benchmark() {
    char text[100001];
    char pat[32];
    int pos[100001];
    int sizes[2] = {1000, 100000};
    int lens[2] = {5, 20};
    srand(12345);
    cout << "Текст  Образец  Линейный,мкс  КМП,мкс  Бойер,мкс" << endl;
    for (int s = 0; s < 2; s++) {
        int n = sizes[s];
        for (int i = 0; i < n; i++) text[i] = (char)('a' + rand() % 4);
        text[n] = '\0';
        for (int l = 0; l < 2; l++) {
            int m = lens[l];
            for (int i = 0; i < m; i++) pat[i] = text[n / 2 + i];
            pat[m] = '\0';
            int reps = 100;
            if (n <= 1000) reps = 2000;
            cout << n << ' ' << m << ' '
                 << measure(1, text, n, pat, m, pos, reps) << ' '
                 << measure(2, text, n, pat, m, pos, reps) << ' '
                 << measure(3, text, n, pat, m, pos, reps) << endl;
        }
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    char raw[MAX_TEXT];
    char text[MAX_TEXT];
    char words[MAX_WORDS][MAX_LEN];

    cout << "1 - ввод с клавиатуры, 2 - чтение из файла: ";
    int source = read_int();
    if (source == 2) {
        char name[100];
        cout << "Имя файла: ";
        read_line(name, 100);
        ifstream in(name);
        if (!in) {
            cout << "Файл не найден." << endl;
            return 0;
        }
        in.getline(raw, MAX_TEXT);
    }
    else {
        cout << "Введите последовательность слов (в конце точка):" << endl;
        read_line(raw, MAX_TEXT);
    }

    edit_text(raw, text);
    fix_case(text);
    int n = split_words(text, words);
    if (n == 0) {
        cout << "В тексте нет слов." << endl;
        return 0;
    }
    cout << "Текст после редактирования: " << text << endl;
    cout << "Количество слов: " << n << endl;

    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "1-показать слова 2-выборка 3-преобразование 4-поиск подстроки ";
        cout << "5-сравнение скорости 6-удалить повторы 0-выход: ";
        choice = read_int();
        if (choice == 1) print_words(words, n);
        else if (choice == 2) select_menu(words, n);
        else if (choice == 3) transform_menu(words, n);
        else if (choice == 4) search_menu(text);
        else if (choice == 5) benchmark();
        else if (choice == 6) unique_words(words, n);
    }
    return 0;
}
