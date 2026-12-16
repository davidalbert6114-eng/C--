#include <iostream>
#include <iomanip>
using namespace std;

// 定義堆疊節點結構：記錄列(i)、行(j)、以及下一個要嘗試的方向(dir)
struct Node {
    int i, j, dir;
};

// 自己實作的 Stack 類別（不使用遞迴與 STL）
class Stack {
private:
    Node* arr;
    int topIdx;
    int capacity;

public:
    Stack(int cap) {
        capacity = cap;
        arr = new Node[capacity];
        topIdx = -1;
    }

    ~Stack() {
        delete[] arr;
    }

    void push(int i, int j, int dir) {
        arr[++topIdx] = {i, j, dir};
    }

    void pop() {
        if (topIdx >= 0) topIdx--;
    }

    Node& peek() {
        return arr[topIdx];
    }

    bool isEmpty() {
        return topIdx == -1;
    }

    int size() {
        return topIdx + 1;
    }
};

// 對應題目圖示中的 K1 到 K8 移動方向偏移量 (di, dj)[cite: 1]
const int di[8] = {-2, -1,  1,  2,  2,  1, -1, -2};
const int dj[8] = { 1,  2,  2,  1, -1, -2, -2, -1};

void solveKnightTour(int n, int startI, int startJ) {
    // 1. 建立 (n+1)x(n+1) 棋盤並全部歸零（0 代表未走過，索引直接使用 1 ~ n）[cite: 1]
    int** board = new int*[n + 1];
    for (int r = 0; r <= n; r++) {
        board[r] = new int[n + 1]();
    }

    // 2. 建立容量為 n*n 的 Stack 物件
    Stack s(n * n);

    // 3. 起點入棧，並在棋盤標記為第 1 步
    s.push(startI, startJ, 0);
    board[startI][startJ] = 1;

    bool found = false;

    // 4. 只要 Stack 還沒空，就持續尋找路徑
    while (!s.isEmpty()) {
        // 如果 Stack 裡已經有 n*n 個點，代表全部格子都走完了
        if (s.size() == n * n) {
            found = true;
            break;
        }

        // 取得目前最頂端狀態的本尊（Reference），以便原地更新 dir
        Node& curr = s.peek();
        bool moved = false;

        // 從上次尚未嘗試的方向開始試 (0 ~ 7 對應 K1 ~ K8)[cite: 1]
        while (curr.dir < 8) {
            int d = curr.dir;
            curr.dir++; // 記錄下次若回溯退回此格時，要試的下一個方向

            int nextI = curr.i + di[d];
            int nextJ = curr.j + dj[d];

            // 檢查是否在棋盤範圍內 (1 ~ n) 且該格尚未走過 (== 0)
            if (nextI >= 1 && nextI <= n && nextJ >= 1 && nextJ <= n && board[nextI][nextJ] == 0) {
                board[nextI][nextJ] = s.size() + 1; // 標記步數
                s.push(nextI, nextJ, 0);            // 新位置推入 Stack
                moved = true;
                break;
            }
        }

        // 5. 若 8 個方向都走不通（死胡同），清除目前格子的標記並 Pop 退回上一步
        if (!moved) {
            board[curr.i][curr.j] = 0;
            s.pop();
        }
    }

    // 6. 輸出結果
    if (found) {
        cout << "成功找到路徑！棋盤移動順序如下：\n";
        for (int r = 1; r <= n; r++) {
            for (int c = 1; c <= n; c++) {
                cout << setw(3) << board[r][c] << " ";
            }
            cout << "\n";
        }
    } else {
        cout << "找不到解 (No solution)!\n";
    }

    // 釋放棋盤動態記憶體（Stack 記憶體會由 ~Stack() 自動釋放）
    for (int r = 0; r <= n; r++) delete[] board[r];
    delete[] board;
}

int main() {
    int n, x, y;
    cout << "請輸入棋盤大小 n 與起始位置 (i, j): ";
    if (cin >> n >> x >> y) {
        solveKnightTour(n, x, y);
    }
    return 0;
}