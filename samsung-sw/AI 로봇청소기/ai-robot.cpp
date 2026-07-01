#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

// 방향 정의: 0 위, 1 오른쪽, 2 아래, 3 왼쪽
int dr[4] = {-1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};

struct Robot {
    int r, c, dir; // dir: 0 위, 1 오, 2 아, 3 왼
};

int N, K, L;
int board[55][55];
bool has_robot[55][55];
vector<Robot> robots;

// 청소 방향 우선순위: 오른쪽 -> 아래쪽 -> 왼쪽 -> 위쪽
int clean_priority[4] = {1, 2, 3, 0};

bool in_range(int r, int c) {
    return r >= 1 && r <= N && c >= 1 && c <= N;
}

// 방향 d를 바라볼 때 청소 대상 4칸(본인, 왼쪽, 앞, 오른쪽) 좌표 반환
void get_clean_cells(int cr, int cc, int d, pair<int, int> cells[4]) {
    cells[0] = {cr, cc};                                       // 본인
    cells[1] = {cr + dr[(d + 3) % 4], cc + dc[(d + 3) % 4]};    // 왼쪽
    cells[2] = {cr + dr[d], cc + dc[d]};                        // 앞(바라보는 방향)
    cells[3] = {cr + dr[(d + 1) % 4], cc + dc[(d + 1) % 4]};    // 오른쪽
}

// 1. 청소기 이동: 가장 가까운 오염 격자로 "한 번에" 이동
void move_robots() {
    for (int i = 0; i < K; i++) {
        int sr = robots[i].r;
        int sc = robots[i].c;

        queue<pair<int, int>> q;
        int visited[55][55];
        for (int r = 1; r <= N; r++)
            for (int c = 1; c <= N; c++) visited[r][c] = -1;

        q.push({sr, sc});
        visited[sr][sc] = 0;

        int min_dist = 1e9;
        int target_r = 1e9, target_c = 1e9;

        // 자기 자신은 탐색 시작점이므로 잠시 벽에서 제외
        has_robot[sr][sc] = false;

        while (!q.empty()) {
            auto [cr, cc] = q.front();
            q.pop();

            int dist = visited[cr][cc];
            if (dist > min_dist) break; // 더 멀어지면 탐색 종료

            if (board[cr][cc] > 0) {
                if (dist < min_dist ||
                    (dist == min_dist &&
                     (cr < target_r || (cr == target_r && cc < target_c)))) {
                    min_dist = dist;
                    target_r = cr;
                    target_c = cc;
                }
            }

            for (int d = 0; d < 4; d++) {
                int nr = cr + dr[d];
                int nc = cc + dc[d];
                if (!in_range(nr, nc)) continue;
                if (visited[nr][nc] != -1) continue;
                if (board[nr][nc] == -1 || has_robot[nr][nc]) continue;

                visited[nr][nc] = dist + 1;
                q.push({nr, nc});
            }
        }

        // 오염 격자를 찾았다면 그 위치로 바로 이동 (경로 도중 칸이 아니라 목적지로 직행)
        if (min_dist != 1e9) {
            robots[i].r = target_r;
            robots[i].c = target_c;
        }

        has_robot[robots[i].r][robots[i].c] = true;
    }
}

// 2. 청소기 청소
void clean_robots() {
    for (int i = 0; i < K; i++) {
        int cr = robots[i].r;
        int cc = robots[i].c;

        int max_clean_amount = -1;
        int best_dir = robots[i].dir;

        for (int p = 0; p < 4; p++) {
            int d = clean_priority[p];
            pair<int, int> cells[4];
            get_clean_cells(cr, cc, d, cells);

            int total_dust = 0;
            for (auto& [r, c] : cells)
                if (in_range(r, c) && board[r][c] > 0)
                    total_dust += min(board[r][c], 20);

            if (total_dust > max_clean_amount) {
                max_clean_amount = total_dust;
                best_dir = d;
            }
        }

        robots[i].dir = best_dir;

        pair<int, int> cells[4];
        get_clean_cells(cr, cc, best_dir, cells);
        for (auto& [r, c] : cells)
            if (in_range(r, c) && board[r][c] > 0)
                board[r][c] -= min(board[r][c], 20);
    }
}

// 3. 먼지 축적
void accumulate_dust() {
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++)
            if (board[i][j] > 0) board[i][j] += 5;
}

// 4. 먼지 확산
void spread_dust() {
    static int temp_spread[55][55];

    for (int r = 1; r <= N; r++) {
        for (int c = 1; c <= N; c++) {
            temp_spread[r][c] = 0;
            if (board[r][c] == 0) {
                int sum_around = 0;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];
                    if (in_range(nr, nc) && board[nr][nc] > 0)
                        sum_around += board[nr][nc];
                }
                temp_spread[r][c] = sum_around / 10;
            }
        }
    }

    for (int r = 1; r <= N; r++)
        for (int c = 1; c <= N; c++)
            if (board[r][c] == 0) board[r][c] += temp_spread[r][c];
}

int get_total_dust() {
    int total = 0;
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++)
            if (board[i][j] > 0) total += board[i][j];
    return total;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> N >> K >> L)) return 0;

    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++)
            cin >> board[i][j];

    for (int i = 0; i < K; i++) {
        int r, c;
        cin >> r >> c;
        robots.push_back({r, c, 0}); // 초기 방향 위쪽
        has_robot[r][c] = true;
    }

    for (int step = 0; step < L; step++) {
        move_robots();
        clean_robots();
        accumulate_dust();
        spread_dust();
        cout << get_total_dust() << "\n";
    }

    return 0;
}