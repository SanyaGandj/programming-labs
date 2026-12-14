#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

double f(double x)
{
    return 2*x*x*x-2*x*x-x+8; //  Определение функции f(x)
}

double F(double x)
{
    return x*x*x*x/2.0-2*x*x*x/3.0-x*x/2.0+8*x; //  Определение первообразной F(x)
}

double trapezia(double *a, double *b, double *h)
{
    double x1, x2, S;
    double step;
    double sum = 0;
    int n;

    n = (int)((*b - *a) / *h); //  Вычисление количества разбиений интервала [a, b]

    if ((*b - *a) / *h > n)
    {
        n = n + 1;
    }

    step = (*b - *a) / n; //  Вычисление шага

    for (int i = 0; i < n; i++)
    {
    x1 = *a + i * step;
    x2 = *a + (i + 1) * step;
    S = (f(x1) + f(x2)) / 2.0 * step;
    sum = sum + S;
    }
    return sum;
}

double integral(double a, double b)
{
    return F(b) - F(a);
}

double absoluteError(double exact, double numerical)
{
    double error = exact - numerical; //  Вычисление абсолютной погрешности
    if (error < 0)
    {
        error = -error; //  Приведение погрешности к положительному значению
    }
    return error;
}

double otnositError(double exact, double numerical)
{
    if (exact == 0)
    {
        printf("Относительная погрешность не определена, так как точное значение равно нулю.\n");
        return -1; //  Если точное значение равно нулю, относительная погрешность не определена
    }

    double error = absoluteError(exact, numerical);

    if (exact < 0)
    {
        exact = -exact; //  Приведение точного значения к положительному значению
    }

    double otnos = error / exact * 100.0; //  Вычисление относительной погрешности

    return otnos;
}

double findRoot(void)
{
    double left = -2.0;
    double right = -1.0;
    double middle;

    while ((right - left)>0.000001)
    {
        middle = (left + right)/2.0;
        if ((f(left)<0 && f(middle)>0)||(f(left)>0 && f(middle)<0))
        {
            right = middle;
        }
        else
        {
            left = middle;
        }
    }
    return middle;
}

void Menu(int selected, double a, double b, double h, int hasLimits, int hasStep)
{
    printf("\033[2J\033[H"); //  Очистка экрана и установка курсора в начало

     printf("\n<<<<< Меню >>>>>\n");

        printf("%s 1. Ввод пределов интегрирования\n", selected == 0 ? "->" : "  ");
        printf("%s 2. Ввод шага\n", selected == 1 ? "->" : "  ");
        printf("%s 3. Информация о функции\n", selected == 2 ? "->" : "  ");
        printf("%s 4. Численный расчет интеграла\n", selected == 3 ? "->" : "  ");
        printf("%s 5. Точный расчет интеграла\n", selected == 4 ? "->" : "  ");
        printf("%s 6. Оценка погрешности\n", selected == 5 ? "->" : "  ");
        printf("%s 7. Выход\n", selected == 6 ? "->" : "  ");
    printf("\n===== Текущие параметры =====\n");
    if (hasLimits)
    {
        printf("Пределы: [%.2f; %.2f]\n", a, b);
    }
    else
    {
        printf("Пределы: не заданы\n");
    }
    if (hasStep)
    {
        printf("Шаг: %.4f\n", h);
    }
    else
    {
        printf("Шаг: не задан\n");
    }
}

void clearInput(void)
{
    scanf("%*s");
}

int main(void)
{
    int selected = 0; //  Переменная для хранения выбранного пункта меню
    int key; //  Переменная для хранения нажатой клавиши
    int running = 1;
    int hasLimits = 0;
    int hasStep = 0;
    double numerical = 0; // Переменная для хранения значения численного расчета интеграла
    double exact = 0; // Переменная для хранения значения точного расчета интеграла
    int hasCalculation = 0;
    int hasExact = 0;
    int choice;
    double a = 0.0, b = 0.0, h = 0.0; // Левый предел, правый предел, шаг
    double root; // Корень
    double absError = 0;
    double otnError = 0; 

    root = findRoot();

    while (running)
    {
        Menu(selected, a, b, h, hasLimits, hasStep);
        
        key = _getch(); /* 224 - навигация, 0 - функциональные клавиши, 13 - Enter, 8 - BackSpace,
                        72 - cтрелка вверх, 80 - стрелка вниз*/
        if (key == 0 || key == 224)
        {
            key = _getch();

            if (key == 72)//Вверх
            {
                selected = selected - 1;
                if (selected<0)
                {
                    selected = 6;
                }
                
            }
            else if (key == 80)//Вниз
            {
                selected = selected + 1;
                if (selected>6)
                {
                    selected = 0;
                }
            }
        }
        else if (key == 13)//Enter
        {
            choice = selected + 1;
            switch (choice)
            {
                case 1:
                    hasCalculation = 0;
                    hasExact = 0;
                    printf("\nВведите пределы интегрирования: ");
                    
                    while (_kbhit())
                    {
                        _getch();
                    }

                    if (scanf("%lf %lf", &a, &b) == 2)
                    {
                        if (a < root)
                        {
                            printf("\nЛевый предел был заменен на %.6f", root);
                            a = root;
                        }
                        if (a >= -10000000 && b <= 10000000 && b >= -10000000 && a <= 10000000)
                        {
                            if (b > a)
                            {
                                hasLimits = 1;
                                printf("\na = %f\nb = %f", a, b);
                            }
                            else
                            {
                                hasLimits = 0;
                                printf("\nОшибка: Некорректные пределы\n");
                            }
                        }
                        else
                        {
                            hasLimits = 0;
                            printf("\nОшибка: Введите числа от -10000000 до 10000000\n");
                        }
                    }
                    else
                    {
                        hasLimits = 0;
                        clearInput();
                        printf("\nОшибка: Необходимо ввести 2 числа\n");
                    }

                    break;
                    
                case 2:
                    hasCalculation = 0;
                    printf("\nВведите шаг: ");

                    while (_kbhit())
                    {
                        _getch();
                    }

                    if (scanf("%lf", &h) == 1)
                    {
                        if (h > 0)
                        {
                            hasStep = 1;
                            printf("\nh = %f\n", h);
                        }
                        else
                        {
                            hasStep = 0;
                            printf("\nОшибка: Шаг должен быть больше нуля\n");
                        }
                    }
                    else
                    {
                        hasStep = 0;
                        clearInput();
                        printf("\nОшибка: Необходимо ввести число\n");
                    }

                    break;
                
                case 3:
                    printf("\nИнформация о функции\n");
                    printf("\nФормула функции: 2*x^3-2*x^2-x+8\n");
                    printf("\nФормула первообразной: x^4/2-2*x^3/3-x^2/2+8*x\n");
                    printf("\nИнтервал локализации корня: [-2; -1]\n");
                    printf("\nЗначение корня функции: %.6f\n", root);
                    break;
                
                case 4:
                    printf("\nЧисленный расчет интеграла\n");
                    if (hasLimits == 1 && hasStep == 1)
                    {
                        printf("a = %f, b = %f, h = %f\n", a, b, h);
                        numerical = trapezia(&a, &b, &h);
                        printf("\nЗначение численного расчета интеграла: %.6f\n", numerical);
                        hasCalculation = 1;
                    }
                    else
                    {
                        printf("\nОшибка: Сначала введите пределы и шаг\n");
                    }
                    break;
                
                case 5:
                    printf("\nТочный расчет интеграла\n");
                    if (hasLimits)
                    {
                        printf("a = %f, b = %f\n", a, b);
                        exact = integral(a,b);
                        printf("\nЗначение точного расчета интеграла: %.6f\n", exact);
                        hasExact = 1;
                    }
                    else
                    {
                        printf("\nОшибка: Сначала введите пределы\n");
                    }
                    break;
                
                case 6:
                    printf("\nОценка погрешности\n");
                    if (hasCalculation && hasExact)
                    {
                        printf("exact = %f, numerical = %f\n", exact, numerical);
                        
                        absError = absoluteError(exact, numerical);
                        printf("\nЗначение абсолютной погрешности: %.6f\n", absError);
                        
                        otnError = otnositError(exact, numerical);
                        if (otnError >= 0)
                        {
                            printf("\nЗначение относительной погрешности: %.6f%%\n", otnError);
                        }
                    }
                    else
                    {
                        printf("\nОшибка: Сначала выполните расчеты интеграла\n");
                    }
                    break;
                
                case 7:
                    running = 0;
                    break;

                default:
                    break;
            }

            if (choice != 7)
            {
                printf("\nНажмитe BackSpace для возврата в меню...");

                while (_getch() != 8)
                {
                }
            }
        }
    }

    return 0;
}