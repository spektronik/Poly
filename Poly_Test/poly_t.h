#pragma once
/**
* @brief Полиномная переменная
*/
typedef struct {
	/** @brief Массив степеней переменных */
	int* degrees;
	/** @brief Массив коэффициентов при переменных */
	int* coefficients;
}poly_t;

/**
* @brief Считывает многочлен в строку
* @example x^2 - 17x + 10
* @return Указатель на строку
*/
char* PolyRead(void);

/**
* @brief Выводит многочлен в консоль
* @param poly_str Указатель на строку с полиномом
*/
void PolyWrite(char* poly_str);

/**
* @brief Очищает строку
* @param poly_str Указатель на строку
*/
void PolyDestroy(char* str);

/**
* @brief Переводит полином из строки в полиномную переменную
* @param str Строка с полиномом
* @return Полином в полиномной переменной
*/
poly_t PolyParse(char* str);

/**
* @brief Переводит полином из полиномной переменной в строку
* @param poly Полином в полиномной переменной
* @return Указатель на строку
*/
char* PolyFormat(poly_t poly);

/**
* @brief Выделяет память для массива чисел
* @param str Указатель на массив чисел
* @param size Размер нужной памяти в байтах
* @return Указатель на массив
*/
poly_t* PolyCreate(int* str, int size);

/**
* @brief Сложение двух полиномов
* @param poly1 Первый полином
* @param poly2 Второй полином
* @return Полином в полиномной переменной
*/
poly_t PolyAdd(poly_t poly1, poly_t poly2);

/**
* @brief Вычитает из одного полинома другой
* @param poly1 Полином, из которого вычитают
* @param poly2 Полином, который вычитают
* @return Полином в полиномной переменной
*/
poly_t PolySub(poly_t poly1, poly_t poly2);

/**
* @brief Умножает один полином на второй
* @param poly1 Первый полином
* @param poly2 Второй полином
* @return Полином в полиномной переменной
*/
poly_t PolyMul(poly_t poly1, poly_t poly2);

/**
* @brief Вычисляет значение полинома в точке
* @param x Точка
* @param poly Полином в полиномной переменной
* @return Значение в точке
*/
int PolyEvaluate(int x, poly_t poly);

/**
* @brief Возвращает коэффициент полинома под данным номером
* @param x Номер коэффициента(начинается с "0")
* @param poly Полином в полиномной переменной
* @return Значение коэффициента
*/
int PolyElement(int x, poly_t poly);

/**
* @brief Создает полином в полиномной переменной (n-1) степени
* @param n Степень полинома (в данном случаем она будет n-1)
* @param poly Массив коэффициентов
* @return Полином в полиномной переменной
*/
poly_t PolyFromInt(int n, int* poly);