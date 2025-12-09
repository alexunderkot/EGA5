#include <algorithm>
#include <iostream>
#include <stack>
#include <functional>
#include <vector>

using namespace std;

int deadline[]{ 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75, 80, 85, 90 };

int arr[][15]{
    {3, 13, 7, 15, 5, 5, 3, 17, 13, 3, 1, 3, 4, 4, 19},
    {23, 9, 11, 8, 11, 22, 10, 15, 4, 6, 5, 5, 7, 9, 10},
    {7, 21, 9, 9, 7, 23, 6, 2, 8, 23, 23, 16, 1, 11, 16},
    {4, 15, 1, 1, 12, 12, 7, 24, 19, 24, 9, 12, 2, 11, 16},
    {5, 6, 1, 17, 23, 5, 7, 9, 4, 16, 22, 20, 16, 22, 12} };

int jobTime[5][15];

void greedyAlg()
{
    vector<int> indices(15);
    for (int i = 0; i < 15; i++) indices[i] = i;

    std::sort(indices.begin(), indices.end(), [&](int a, int b) {
        return deadline[a] < deadline[b];
        });

    int deadline_temp[15];
    int arr_temp[5][15];

    for (int j = 0; j < 15; j++) {
        int original_idx = indices[j];
        deadline_temp[j] = deadline[original_idx];
        for (int i = 0; i < 5; i++) {
            arr_temp[i][j] = arr[i][original_idx];
        }
    }

    for (int j = 0; j < 15; j++) {
        deadline[j] = deadline_temp[j];
        for (int i = 0; i < 5; i++) {
            arr[i][j] = arr_temp[i][j];
        }
    }

    cout << "Initial rearrangement: ";
    for (int j = 0; j < 15; j++) {
        cout << (j + 1) << " --> " << (indices[j] + 1);
        if (j < 14) cout << ", ";
        if (j == 9) cout << "\n ";
    }
    cout << "\n\n";

    cout << "Deadlines:\n";
    for (int j = 0; j < 15; j++) {
        cout << deadline[j] << " ";
    }
    cout << "\n\nTime matrix:\n";
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 15; j++) {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;

    int fine = 0;
    int k = 0;

    jobTime[0][0] = arr[0][0];
    for (int i = 1; i < 15; i++) {
        jobTime[0][i] = arr[0][i] + jobTime[0][i - 1];
    }
    for (int i = 1; i < 5; i++) {
        jobTime[i][0] = arr[i][0] + jobTime[i - 1][0];
    }

    int task_fine_0 = max(0, jobTime[4][0] - deadline[0]);
    cout << "=== STEP " << ++k << " ===" << endl;
    cout << "Selected task: " << 0 << endl;
    cout << "Task deadline: " << deadline[0] << endl;
    cout << "Task fine: " << task_fine_0 << endl;
    cout << "Current permutation: " << (indices[0] + 1);
    for (int j = 1; j <= 0; j++) {
        cout << " --> " << (indices[j] + 1);
    }
    cout << endl;
    int current_fine = task_fine_0;
    cout << "Current total fine: " << current_fine << "\n" << endl;
            bool fl = false;

    for (int i = 1; i < 5; i++) {
        for (int j = 1; j < 15; j++) {
            jobTime[i][j] = max(jobTime[i - 1][j], jobTime[i][j - 1]) + arr[i][j];
            int task_fine = max(0, jobTime[4][j] - deadline[j]);
            if (k == 1 && fl == false) {k = 0; fl = true;}
            if (k == 42) k = 1;
            cout << "=== STEP " << ++k << " ===" << endl;
            cout << "Selected task: " << j << endl;
            cout << "Task deadline: " << deadline[j] << endl;
            cout << "Task fine: " << task_fine << endl;

            cout << "Current permutation: " << (indices[0] + 1);
            for (int idx = 1; idx <= j; idx++) {
                cout << " --> " << (indices[idx] + 1);
            }
            cout << endl;

            current_fine = 0;
            for (int task = 0; task <= j; task++) {
                current_fine += max(0, jobTime[4][task] - deadline[task]);
            }
            cout << "Current total fine: " << current_fine << "\n" << endl;
        }
    }

    cout << "=== FINAL SOLUTION ===" << endl;
    fine = 0;
    for (int j = 0; j < 15; j++) {
        int task_fine = max(0, jobTime[4][j] - deadline[j]);
        fine += task_fine;
        cout << "Fine for task " << j << " (original " << (indices[j] + 1) << "): " << task_fine << endl;
    }

    cout << "\nFinal permutation: ";
    for (int j = 0; j < 15; j++) {
        cout << (indices[j] + 1);
        if (j < 14) cout << " --> ";
    }
    cout << "\nFinal total fine: " << fine << endl;
}

int main()
{
    greedyAlg();
    return 0;
}