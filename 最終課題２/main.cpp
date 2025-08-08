#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Task {
    string title;
    bool done{ false };
};

void add_task(vector<Task>& tasks) {
    cout << "追加するタスク: ";
    string s; getline(cin >> ws, s);
    tasks.push_back(Task{ s, false });
    cout << "追加しました\n";
}

void list_tasks(const vector<Task>& tasks) {
    cout << "\n=== 現在のタスク ===\n";
    if (tasks.empty()) { cout << "なし\n"; return; }
    int idx = 1;
    // ★ イテレーター使用
    for (auto it = tasks.begin(); it != tasks.end(); ++it, ++idx) {
        cout << idx << ". [" << (it->done ? "x" : " ") << "] " << it->title << "\n";
    }
}

void remove_task(vector<Task>& tasks) {
    list_tasks(tasks);
    if (tasks.empty()) return;
    cout << "削除する番号: ";
    int n; cin >> n;
    if (1 <= n && n <= (int)tasks.size()) {
        // ★ イテレーター使用
        auto it = tasks.begin();
        advance(it, n - 1);
        tasks.erase(it);
        cout << "削除しました\n";
    }
    else {
        cout << "無効な番号\n";
    }
}

void toggle_done(vector<Task>& tasks) {
    list_tasks(tasks);
    if (tasks.empty()) return;
    cout << "完了とする番号: ";
    int n; cin >> n;
    if (1 <= n && n <= (int)tasks.size()) {
        auto it = tasks.begin();
        advance(it, n - 1);
        it->done = !it->done;
        cout << "更新しました\n";
    }
    else {
        cout << "無効な番号\n";
    }
}

int main() {
    vector<Task> tasks;
    while (true) {
        cout << "\n=== ToDo ===\n"
            << "1. 追加  2. 一覧  3. 削除  4. 完了切替  5. 終了\n"
            << "選択: ";
        int c; if (!(cin >> c)) break;
        switch (c) {
        case 1: add_task(tasks); break;
        case 2: list_tasks(tasks); break;
        case 3: remove_task(tasks); break;
        case 4: toggle_done(tasks); break;
        case 5: cout << "終了\n"; return 0;
        default: cout << "無効な選択\n";
        }
    }
}
