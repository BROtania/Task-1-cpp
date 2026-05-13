#include <iostream>
#include <string>
#include <chrono>
#include <thread>

#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"

#ifdef _WIN32
	#include <windows.h>
#endif


using namespace std;


// тестовая функция скачивания одного файла
void func1()
{
	httplib::SSLClient cli("bolid.ru");

	cli.enable_server_certificate_verification(false);

	std::ofstream file("logo.png", std::ios::binary);

	if (!file)
	{
		std::cerr << "Не удалось открыть файл\n";
		system("pasuse");
		exit(1);
	}

	// переделанный пример из документации
	auto res = cli.Get("/bld/images/logo.png",
		[&](const char* data, size_t len)
		{
			file.write(data, static_cast<std::streamsize>(len));

			// если запись сломалась -> остановить скачивание
			return static_cast<bool>(file);
		});

	// TODO: переименовывание в случае совпадения


	// НЕ ДЛЯ МНОГОПОТОЧНОСТИ
	if (res == nullptr) cout << "err - no connection\n";
	else if (res->status == 200) cout << "file was downloaded\n";
	else cout << res->status << " - " << res->reason << endl;
}





int main(int argc, char *argv[])
{
	setlocale(LC_ALL, "");

#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
#endif


    wcout << L"Запуск программы\n";



	chrono::time_point<chrono::steady_clock> start, end;
	start = chrono::steady_clock::now();


	
	func1();

	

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