#pragma comment(lib, "ws2_32.lib")
#include <winsock2.h>
#include <windows.h>
#include <iostream>
#include <string>
#pragma warning(disable: 4996)

SOCKET Connection;
HWND hEdit;

// Функция обработки сообщений
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    case WM_COMMAND:
        if (LOWORD(wParam) == 1) { // ID кнопки "Отправить"
            char buffer[256];
            GetWindowText(hEdit, buffer, sizeof(buffer));
            int msg_size = strlen(buffer);
            send(Connection, (char*)&msg_size, sizeof(int), NULL);
            send(Connection, buffer, msg_size, NULL);
            SetWindowText(hEdit, ""); // Очистить поле ввода
        }
        return 0;

    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

// Функция для обработки сообщений от сервера
void ClientHandler() {
    int msg_size;
    while (true) {
        recv(Connection, (char*)&msg_size, sizeof(int), NULL);
        char* msg = new char[msg_size + 1];
        msg[msg_size] = '0';
        recv(Connection, msg, msg_size, NULL);

        // Выводим сообщение в консоль (можно добавить вывод в GUI)
        std::cout << msg << std::endl;

        delete[] msg;
    }
}

int main(int argc, char* argv[]) {
    // WSAStartup
    WSAData wsaData;
    WORD DLLVersion = MAKEWORD(2, 1);
    if (WSAStartup(DLLVersion, &wsaData) != 0) {
        std::cout << "Error" << std::endl;
        exit(1);
    }

    SOCKADDR_IN addr;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(1111);
    addr.sin_family = AF_INET;

    Connection = socket(AF_INET, SOCK_STREAM, NULL);
    if (connect(Connection, (SOCKADDR*)&addr, sizeof(addr)) != 0) {
        std::cout << "Error: failed connect to server.\n";
        return 1;
    }
    std::cout << "Connected!\n";

    // Создаем поток для обработки сообщений от сервера
    CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)ClientHandler, NULL, NULL, NULL);

    // Создание окна
    const char CLASS_NAME[] = "ChatWindowClass";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        "Chat Client",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 400, 300,
        NULL,
        NULL,
        GetModuleHandle(NULL),
        NULL
    );

    hEdit = CreateWindowEx(
        0,
        "EDIT",
        "",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        10, 10, 300, 20,
        hwnd,
        NULL,
        GetModuleHandle(NULL),
        NULL
    );

    CreateWindowEx(
        0,
        "BUTTON",
        "Отправить",
        WS_CHILD | WS_VISIBLE,
        320, 10, 70, 20,
        hwnd,
        (HMENU)1,
        GetModuleHandle(NULL),
        NULL
    );

    ShowWindow(hwnd, SW_SHOW);

    // Основной цикл обработки сообщений
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    closesocket(Connection);
    WSACleanup();

    return 0;
}
