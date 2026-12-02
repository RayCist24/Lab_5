#define NOMINMAX
#include <windows.h>

#include "lab_work.h"

int main() {
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001);
	LabWork::Run();
	return 0;
}