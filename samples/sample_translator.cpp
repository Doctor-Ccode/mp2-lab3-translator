#include "translator.h"

#include <iostream>
#include <sstream>

int main()
{
  std::cout << "Введите выражение (например, a + 12 * (b - 3))\n";
  std::string expression;
  if (!std::getline(std::cin, expression))
    return 1;

  try
  {
    const std::string rpn = Translator::ToRPN(expression);
    std::cout << "Обратная польская запись: " << rpn << '\n';

    std::map<char, int> vars;
    for (char c : expression)
    {
      if ((('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z')) && !vars.count(c))
      {
        std::cout << c << " = ";
        std::string line;
        std::getline(std::cin, line);
        std::istringstream input(line);
        int value;
        char extra;
        if (!(input >> value) || (input >> extra))
          throw std::invalid_argument("Ожидалось целое число");
        vars[c] = value;
      }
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
