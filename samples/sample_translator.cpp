#include "translator.h"
#include <iostream>

int main()
{
  try
  {
    std::cout << "Введите выражение (например, a + 12 * (b - 3))\n";
    String expression;
    char c;
    while (std::cin.get(c) && c != '\n')
      expression += c;

    const String rpn = Translator::ToRPN(expression);
    std::cout << "Обратная польская запись: " << rpn.c_str() << '\n';

    Vector<Translator::Variable> vars;
    for (Size i = 0; i < expression.size(); ++i)
    {
      c = expression[i];
      if (!(('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z')))
        continue;
      int value;
      if (Translator::FindVariable(vars, c, value))
        continue;

      std::cout << c << " = ";
      if (!(std::cin >> value))
        throw InputError("Ожидалось целое число");
      char rest;
      while (std::cin.get(rest) && rest != '\n')
        if (rest != ' ' && rest != '\t' && rest != '\r')
          throw InputError("Ожидалось целое число");
      vars.push_back({c, value});
    }

    const int value = Translator::Evaluate(expression, vars);
    std::cout << "Результат: " << value << '\n';
  }
  catch (const LabError& e)
  {
    std::cerr << "Ошибка: " << e.message << '\n';
    return 1;
  }
}
