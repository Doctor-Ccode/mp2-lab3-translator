#ifndef MP2_TRANSLATOR_H
#define MP2_TRANSLATOR_H

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <limits>
#include <map>
#include <memory>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>

inline constexpr std::size_t MAX_VECTOR_SIZE = 100000000;

// Динамический массив. Размер и количество выделенных ячеек хранятся отдельно.
template<class T>
class Vector
{
  std::unique_ptr<T[]> data;
  std::size_t length = 0;
  std::size_t capacity = 0;

public:
  explicit Vector(std::size_t size = 0)
  {
    if (size > MAX_VECTOR_SIZE)
      throw std::out_of_range("Слишком большой размер вектора");
    if (size != 0)
      data = std::make_unique<T[]>(size);
    length = capacity = size;
  }

  Vector(const Vector& other) : Vector(other.length)
  {
    for (std::size_t i = 0; i < length; ++i)
      data[i] = other.data[i];
  }

  Vector(Vector&& other) noexcept
    : data(std::move(other.data)),
      length(std::exchange(other.length, 0)),
      capacity(std::exchange(other.capacity, 0)) {}

  Vector& operator=(Vector other) noexcept
  {
    data.swap(other.data);
    std::swap(length, other.length);
    std::swap(capacity, other.capacity);
    return *this;
  }

  std::size_t size() const noexcept { return length; }
  bool empty() const noexcept { return length == 0; }

  T& operator[](std::size_t i) { return data[i]; }
  const T& operator[](std::size_t i) const { return data[i]; }

  T& at(std::size_t i)
  {
    if (i >= length)
      throw std::out_of_range("Индекс за границами вектора");
    return data[i];
  }

  const T& at(std::size_t i) const
  {
    if (i >= length)
      throw std::out_of_range("Индекс за границами вектора");
    return data[i];
  }

  T& back() { return at(length - 1); }
  const T& back() const { return at(length - 1); }

  void push_back(const T& value)
  {
    if (length == MAX_VECTOR_SIZE)
      throw std::out_of_range("Достигнут предел размера вектора");

    if (length == capacity)
    {
      const std::size_t next = capacity == 0 ? 1 : std::min(capacity * 2, MAX_VECTOR_SIZE);
      auto buffer = std::make_unique<T[]>(next);
      for (std::size_t i = 0; i < length; ++i)
        buffer[i] = data[i];
      // value может ссылаться на элемент старого массива.
      buffer[length] = value;
      data.swap(buffer);
      capacity = next;
    }
    else
      data[length] = value;
    ++length;
  }

  void pop_back()
  {
    if (empty())
      throw std::out_of_range("Вектор пуст");
    data[length - 1] = T{};
    --length;
  }

  bool operator==(const Vector& other) const
  {
    if (length != other.length)
      return false;
    for (std::size_t i = 0; i < length; ++i)
      if (!(data[i] == other.data[i]))
        return false;
    return true;
  }

  bool operator!=(const Vector& other) const { return !(*this == other); }

  friend std::ostream& operator<<(std::ostream& stream, const Vector& v)
  {
    for (std::size_t i = 0; i < v.size(); ++i)
      stream << v[i] << ' ';
    return stream;
  }
};

template<class T>
class Stack
{
  Vector<T> elements;

public:
  bool empty() const noexcept { return elements.empty(); }
  std::size_t size() const noexcept { return elements.size(); }
  void push(const T& value) { elements.push_back(value); }
  const T& top() const { return elements.back(); }

  T pop()
  {
    T value = top();
    elements.pop_back();
    return value;
  }
};

// Очередь на двух стеках. При переносе порядок элементов меняется на обратный.
template<class T>
class Queue
{
  Stack<T> input;
  Stack<T> output;

  void prepareOutput()
  {
    if (!output.empty())
      return;

    while (!input.empty())
    {
      output.push(input.top());
      input.pop();
    }
  }

public:
  bool empty() const noexcept { return input.empty() && output.empty(); }
  std::size_t size() const noexcept { return input.size() + output.size(); }
  void enqueue(const T& value) { input.push(value); }

  const T& front()
  {
    prepareOutput();
    return output.top();
  }

  T dequeue()
  {
    prepareOutput();
    return output.pop();
  }
};

// Очередь на циклическом буфере фиксированной ёмкости.
template<class T>
class CircularQueue
{
  Vector<T> buffer;
  std::size_t head = 0;
  std::size_t count = 0;

public:
  explicit CircularQueue(std::size_t capacity = 10) : buffer(capacity)
  {
    if (capacity == 0)
      throw std::invalid_argument("Ёмкость очереди должна быть положительной");
  }

  CircularQueue(const CircularQueue&) = default;
  CircularQueue& operator=(const CircularQueue&) = default;

  CircularQueue(CircularQueue&& other) noexcept
    : buffer(std::move(other.buffer)),
      head(std::exchange(other.head, 0)),
      count(std::exchange(other.count, 0)) {}

  CircularQueue& operator=(CircularQueue&& other) noexcept
  {
    if (this != &other)
    {
      buffer = std::move(other.buffer);
      head = std::exchange(other.head, 0);
      count = std::exchange(other.count, 0);
    }
    return *this;
  }

  std::size_t size() const noexcept { return count; }
  bool empty() const noexcept { return count == 0; }
  bool full() const noexcept { return count == buffer.size(); }

  void enqueue(const T& value)
  {
    if (full())
      throw std::overflow_error("Очередь заполнена");
    buffer[(head + count) % buffer.size()] = value;
    ++count;
  }

  const T& front() const
  {
    if (empty())
      throw std::out_of_range("Очередь пуста");
    return buffer[head];
  }

  T dequeue()
  {
    T value = front();
    buffer[head] = T{};
    head = (head + 1) % buffer.size();
    --count;
    return value;
  }
};

// Алгоритм сортировочной станции. В выходную очередь попадают готовые
// операнды и те операции, для которых уже прочитаны оба аргумента.
class Translator
{
  static bool digit(char c) { return '0' <= c && c <= '9'; }
  static bool letter(char c)
  {
    return ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z');
  }

  static int priority(const std::string& op)
  {
    if (op == "u-" || op == "u+") return 3;
    if (op == "*" || op == "/") return 2;
    if (op == "+" || op == "-") return 1;
    return 0;
  }

  static int checked(long long value)
  {
    if (value < std::numeric_limits<int>::min() || value > std::numeric_limits<int>::max())
      throw std::overflow_error("Результат не помещается в int");
    return static_cast<int>(value);
  }

  static int calculate(long long left, long long right, char op)
  {
    switch (op)
    {
      case '+': return checked(left + right);
      case '-': return checked(left - right);
      case '*': return checked(left * right);
      case '/':
        if (right == 0)
          throw std::invalid_argument("Деление на ноль");
        return checked(left / right);
      default: throw std::invalid_argument("Неизвестная операция");
    }
  }

public:
  static Queue<std::string> Translate(const std::string& expression)
  {
    Queue<std::string> result;
    Stack<std::string> operations;
    bool needOperand = true;

    for (std::size_t i = 0; i < expression.size(); )
    {
      const char c = expression[i++];
      if (std::isspace(static_cast<unsigned char>(c)))
        continue;

      if (digit(c) || letter(c))
      {
        if (!needOperand)
          throw std::invalid_argument("Между операндами пропущен знак операции");
        const std::size_t start = i - 1;
        if (digit(c))
          while (i < expression.size() && digit(expression[i]))
            ++i;
        result.enqueue(expression.substr(start, i - start));
        needOperand = false;
      }
      else if (c == '(')
      {
        if (!needOperand)
          throw std::invalid_argument("Перед скобкой пропущен знак операции");
        operations.push("(");
      }
      else if (c == ')')
      {
        if (needOperand)
          throw std::invalid_argument("Перед закрывающей скобкой нет операнда");
        while (!operations.empty() && operations.top() != "(")
          result.enqueue(operations.pop());
        if (operations.empty())
          throw std::invalid_argument("Нет открывающей скобки");
        operations.pop();
      }
      else
      {
        const std::string op(1, c);
        if (priority(op) == 0)
          throw std::invalid_argument("Недопустимый символ: " + op);

        // Знак в начале выражения или после операции относится к одному аргументу.
        if (needOperand)
        {
          if (c != '+' && c != '-')
            throw std::invalid_argument("Нет левого операнда");
          operations.push("u" + op);
          continue;
        }
        while (!operations.empty() && priority(operations.top()) >= priority(op))
          result.enqueue(operations.pop());
        operations.push(op);
        needOperand = true;
      }
    }

    if (needOperand)
      throw std::invalid_argument("Ожидался операнд");
    while (!operations.empty())
    {
      if (operations.top() == "(")
        throw std::invalid_argument("Нет закрывающей скобки");
      result.enqueue(operations.pop());
    }
    return result;
  }

  static std::string ToRPN(const std::string& expression)
  {
    auto tokens = Translate(expression);
    std::string text;
    while (!tokens.empty())
    {
      if (!text.empty())
        text += ' ';
      text += tokens.dequeue();
    }
    return text;
  }

  static int Evaluate(const std::string& expression, const std::map<char, int>& vars = {})
  {
    auto tokens = Translate(expression);
    Stack<int> values;
    while (!tokens.empty())
    {
      const std::string token = tokens.dequeue();
      if (digit(token[0]))
      {
        long long number = std::stoll(token);
        // Модуль минимального int на единицу больше максимального int.
        if (!tokens.empty() && tokens.front() == "u-")
        {
          number = -number;
          tokens.dequeue();
        }
        values.push(checked(number));
      }
      else if (token == "u-" || token == "u+")
      {
        if (token == "u-")
          values.push(checked(-static_cast<long long>(values.pop())));
      }
      else if (letter(token[0]))
      {
        auto it = vars.find(token[0]);
        if (it == vars.end())
          throw std::invalid_argument("Не задана переменная " + token);
        values.push(it->second);
      }
      else
      {
        const int right = values.pop();
        const int left = values.pop();
        values.push(calculate(left, right, token[0]));
      }
    }
    return values.pop();
  }
};

using translator = Translator;

#endif
