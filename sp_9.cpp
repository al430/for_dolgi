// sp_9.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <stack>
#include <windows.h>

using namespace std;

stack<HANDLE> wordStack;
stack<HANDLE> excelStack;
stack<HANDLE> paintStack;
stack<HANDLE> notepadStack;

const wchar_t* PATH_WORD = L"C:\\Program Files\\Microsoft Office\\root\\Office16\\WINWORD.EXE";
const wchar_t* PATH_EXCEL = L"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.EXE";
const wchar_t* PATH_PAINT = L"mspaint.exe";
const wchar_t* PATH_NOTEPAD = L"notepad.exe";

bool startProcess(stack<HANDLE>& st_pr, const wchar_t* path) {
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    wchar_t cmdLine[MAX_PATH];
    wcsncpy_s(cmdLine, path, _TRUNCATE);

    if (!CreateProcessW(NULL, cmdLine, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        return false;
    }

    CloseHandle(pi.hThread);
    st_pr.push(pi.hProcess);
    return true;
}

bool closeProcess(stack<HANDLE>& st_pr) {
    if (st_pr.empty()) {
        return false;
    }

    HANDLE hProcess = st_pr.top();
    st_pr.pop();

    TerminateProcess(hProcess, 0);
    CloseHandle(hProcess);
    return true;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int choice;

    cout << "1-4: Open | 5-8: Close | 0: Exit" << endl;

    while (true) {
        cout << "> ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(32767, '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1: if (!startProcess(wordStack, PATH_WORD)) cout << "Error" << endl; break;
        case 2: if (!startProcess(excelStack, PATH_EXCEL)) cout << "Error" << endl; break;
        case 3: if (!startProcess(paintStack, PATH_PAINT)) cout << "Error" << endl; break;
        case 4: if (!startProcess(notepadStack, PATH_NOTEPAD)) cout << "Error" << endl; break;

        case 5: closeProcess(wordStack); break;
        case 6: closeProcess(excelStack); break;
        case 7: closeProcess(paintStack); break;
        case 8: closeProcess(notepadStack); break;
        }
    }

    while (!wordStack.empty())    closeProcess(wordStack);
    while (!excelStack.empty())   closeProcess(excelStack);
    while (!paintStack.empty())   closeProcess(paintStack);
    while (!notepadStack.empty()) closeProcess(notepadStack);

    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
