#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <chrono>
#include <thread>

#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"

#ifdef _WIN32
	#include <windows.h>
#endif


using namespace std;

filesystem::path urlDir = "C:/C++/Task-1-cpp/URLs.txt"; // ссылка на файл со списком URL (test)
filesystem::path endDir = "C:/C++/Task-1-cpp/temp"; // конечная директория (test)
int threadsCount = 4; // кол-во одновременно загружаемых файлов (потоков) (test)

mutex fileMutex;




void thread_work(ifstream& file)
{
	string line;

	while (true)
	{
		{
			lock_guard<mutex> lock(fileMutex);

			if (!getline(file, line)) return;
			if (line.empty() || line == "\n") continue;

			cout << "getline\n";
		}

		// код скачивания
		// mutex, код загрузки
	}
}


void process(const filesystem::path& urlPath, const filesystem::path& dirPath, int maxThreads)
{
	ifstream file(urlPath);
	if (!file) return;
	

	vector<thread> threads;
	threads.reserve(maxThreads);

	for (int i = 0; i < maxThreads; ++i)
	{

		threads.emplace_back(thread_work, std::ref(file));
	}

	// инструкции после создания потоков выполняются далее
	for (auto& th : threads)
	{
		th.join();
	}
}

/*
bool thread_func(string line, const filesystem::path& dirPath)
{
	// Предаброботка строки

	line;

	string host, filename;

	bool https;


	// Подключение к сайту
	// Выбор hhtp/https
	if (https) // http
	{
		httplib::SSLClient cli(host);

		cli.enable_server_certificate_verification(false);

		// пробное подключение (???)

		ofstream file(filename, std::ios::binary);

		if (!file)
		{
			std::cerr << "Не удалось открыть файл\n";
			exit(1);
		}

		// порционное скачивание и запись в файл
		auto res = cli.Get("/bld/images/logo.png",
			[&](const char* data, size_t len)
			{
				file.write(data, static_cast<std::streamsize>(len));

				// если запись сломалась -> остановить скачивание
				return static_cast<bool>(file);
			});

		// НЕ ДЛЯ МНОГОПОТОЧНОСТИ
		if (res == nullptr) cout << "err - no connection\n";
		else if (res->status == 200) cout << "file was downloaded\n";
		else cout << res->status << " - " << res->reason << endl;
	}




}
*/



int main(int argc, char *argv[])
{
	setlocale(LC_ALL, "");

#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
#endif

	wcout << L"Запуск программы\n";

	// Установка аргументов
	//if (argc < 4) return 1;
	//urlDir = argv[1];
	//endDir = argv[2];
	//threadsCount = atoi(argv[3]);


	// Старт таймера
	chrono::time_point<chrono::steady_clock> start, end;
	start = chrono::steady_clock::now();


	
	// Основная функция
	process(urlDir, endDir, threadsCount);


	
	// Конец таймера
	end = chrono::steady_clock::now();
	auto duration = end - start;
	int dur = chrono::duration_cast<chrono::microseconds>(duration).count();

	wcout << L"(Время выполнения: ";
	cout << dur % 1 << "s ";
	cout << dur % 100 << "ms ";
	cout << dur % 1000 << "mcs)\n";

	wcout << L"Завершение программы\n";
	
	
	system("pause");
	return 0;
}


/*
ОГРАНИЧЕНИЯ:
✔︎ c++17
Библиотеки с открытой лицензией (без curl)
Память: размеры загружаемых файлов не должны влиять на общее потребление памяти программы.
✔︎(доп. кроссплатформенность)
✔︎- Linux: gcc
✔︎- Windows: msvc


ВХОДНЫЕ ПАРАМЕТРЫ (гарантировано):
✔︎Кол-во аргументов: 4
✔︎- (база) место запуска
- (локальный/абсолютный) путь до файла со списком URL. (Гарантируется что путь корректный, файл существует, программа обладает правами на чтение файла)
- (локальный/абсолютный) путь до конечного каталога. (Гарантируется, что путь является валидным для целевой системы и у программы есть все необходимые права на создание необходимых каталогов и запись файлов. Указанный каталог и путь к нему могут не существовать.)
- число (диапозон 1...999) - одновременное кол-во загружаемых файлов


ТРЕБОВАНИЯ:
Оформление Readme.md (с описанием программы а так же указанием списка требуемых для сборки библиотек (включая версии) со ссылками на эти библиотеки (репозитории github\gitlab, страницы загрузки на официальных сайтах).)
Фиксация событий:
✔︎- запуск программы
- входные параметры
- начало загрузки файла
- окончание загрузки файла
- ответ от сервера с кодом отличным от 200 ОК
✔︎- (время выполнения) не ниже миллисекунд
✔︎- завершение программы


ЗАДАНИЕ:
Сохранить на диск файлы по списку URL в файле.
- Имя: Именем сохраняемого файла берётся имя из заголовка "Content-Disposition" типа "attachment". В случае отсутствия заголовка именем файла берётся часть строки изначального URL после последнего символа "/". Невалидные для имени символы необходимо заменить символом "_".
- Совпадение имени: к имени файла добавляется (1), (2), ...
✔︎Вывод ошибок ответа от сервера (отлично от кода 200)
Одновременное кол-во загружаемых файлов от 4го параметра (0...999)
Распараллелить загрузки

*/