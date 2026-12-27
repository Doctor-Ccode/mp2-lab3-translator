#include "translator.h"
#include <iostream>

int main()
{
  try
  {
    std::cout << "Введите выражение (например, a + 12 * (b - 3))\n";
    std::string expression;
    std::getline(std::cin, expression);

    const std::string rpn = Translator::ToRPN(expression);
    std::cout << "Обратная польская запись: " << rpn << '\n';

    int vars[52][2] = {};
    int count = 0;
    for (char c : expression)
    {
      if (!(('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z')))
        continue;
      int value;
      if (Translator::FindVariable(vars, c, value))
        continue;

      std::cout << c << " = ";
      if (!(std::cin >> value))
        throw std::invalid_argument("Ожидалось целое число");
      std::string rest;
      std::getline(std::cin, rest);
      if (rest.find_first_not_of(" \t\r\v\f") != std::string::npos)
        throw std::invalid_argument("Ожидалось целое число");
      vars[count][0] = c;
      vars[count][1] = value;
      ++count;
    }

    const int value = Translator::Evaluate(expression, vars);
    std::cout << "Результат: " << value << '\n';
  }
  catch (const std::exception& e)
  {
    std::cerr << "Ошибка: " << e.what() << '\n';
    return 1;
  }
}
