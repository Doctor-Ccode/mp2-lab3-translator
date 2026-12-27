#ifndef MP2_TRANSLATOR_H
#define MP2_TRANSLATOR_H

#include <iostream>

using Size = decltype(sizeof(0));

struct LabError
{
  const char* message;
  explicit LabError(const char* text) : message(text) {}
};

struct RangeError : LabError { using LabError::LabError; };
struct InputError : LabError { using LabError::LabError; };
struct OverflowError : LabError { using LabError::LabError; };

inline constexpr Size MAX_VECTOR_SIZE = 100000000;

// Динамический массив. Размер и количество выделенных ячеек хранятся отдельно.
template<class T>
class Vector
{
  T* data = nullptr;
  Size length = 0;
  Size capacity = 0;

public:
  explicit Vector(Size size = 0)
  {
    if (size > MAX_VECTOR_SIZE)
      throw RangeError("Слишком большой размер вектора");
    if (size != 0)
      data = new T[size]();
    length = capacity = size;
  }

  ~Vector() { delete[] data; }

  Vector(const Vector& other) : Vector(other.length)
  {
    for (Size i = 0; i < length; ++i)
      data[i] = other.data[i];
  }

  Vector(Vector&& other) noexcept
  {
    swap(other);
  }

  Vector& operator=(Vector other) noexcept
  {
    swap(other);
    return *this;
  }

  void swap(Vector& other) noexcept
  {
    T* oldData = data;
    Size oldLength = length;
    Size oldCapacity = capacity;
    data = other.data;
    length = other.length;
    capacity = other.capacity;
    other.data = oldData;
    other.length = oldLength;
    other.capacity = oldCapacity;
  }

  Size size() const noexcept { return length; }
  bool empty() const noexcept { return length == 0; }

  const T* begin() const noexcept { return data; }
  const T* end() const noexcept { return empty() ? data : data + length; }

  T& operator[](Size i) { return data[i]; }
  const T& operator[](Size i) const { return data[i]; }

  T& at(Size i)
  {
    if (i >= length)
      throw RangeError("Индекс за границами вектора");
    return data[i];
  }

  const T& at(Size i) const
  {
    if (i >= length)
      throw RangeError("Индекс за границами вектора");
    return data[i];
  }

  T& back() { return at(length - 1); }
  const T& back() const { return at(length - 1); }

  void push_back(const T& value)
  {
    if (length == MAX_VECTOR_SIZE)
      throw RangeError("Достигнут предел размера вектора");

    if (length == capacity)
    {
      Size next = capacity == 0 ? 1 : capacity * 2;
      if (next > MAX_VECTOR_SIZE)
        next = MAX_VECTOR_SIZE;

      // Временный вектор освободит память, даже если копирование прервётся.
      Vector buffer(next);
      for (Size i = 0; i < length; ++i)
        buffer[i] = data[i];
      // value может ссылаться на элемент старого массива.
      buffer[length] = value;
      buffer.length = length;
      swap(buffer);
    }
    else
      data[length] = value;
    ++length;
  }

  void pop_back()
  {
    if (empty())
      throw RangeError("Вектор пуст");
    data[length - 1] = T{};
    --length;
  }

  bool operator==(const Vector& other) const
  {
    if (length != other.length)
      return false;
    for (Size i = 0; i < length; ++i)
      if (!(data[i] == other.data[i]))
        return false;
    return true;
  }

  bool operator!=(const Vector& other) const { return !(*this == other); }

  friend std::ostream& operator<<(std::ostream& stream, const Vector& v)
  {
    for (Size i = 0; i < v.size(); ++i)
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
  Size size() const noexcept { return elements.size(); }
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
  Size size() const noexcept { return input.size() + output.size(); }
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
  Size head = 0;
  Size count = 0;

public:
  explicit CircularQueue(Size capacity = 10) : buffer(capacity)
  {
    if (capacity == 0)
      throw InputError("Ёмкость очереди должна быть положительной");
  }

  CircularQueue(const CircularQueue&) = default;

  CircularQueue(CircularQueue&& other) noexcept
    : head(other.head), count(other.count)
  {
    buffer.swap(other.buffer);
    other.head = other.count = 0;
  }

  CircularQueue& operator=(CircularQueue other) noexcept
  {
    buffer.swap(other.buffer);
    head = other.head;
    count = other.count;
    return *this;
  }

  Size size() const noexcept { return count; }
  bool empty() const noexcept { return count == 0; }
  bool full() const noexcept { return count == buffer.size(); }

  void enqueue(const T& value)
  {
    if (full())
      throw OverflowError("Очередь заполнена");
    buffer[(head + count) % buffer.size()] = value;
    ++count;
  }

  const T& front() const
  {
    if (empty())
      throw RangeError("Очередь пуста");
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

// Строка хранит символы и завершающий ноль в собственном векторе.
class String
{
  Vector<char> chars;

public:
  String() = default;
  String(const char* text)
  {
    while (*text)
      *this += *text++;
  }

  Size size() const { return chars.empty() ? 0 : chars.size() - 1; }
  bool empty() const { return size() == 0; }
  const char* c_str() const { return chars.empty() ? "" : chars.begin(); }
  char operator[](Size i) const { return c_str()[i]; }

  String& operator+=(char c)
  {
    if (chars.empty())
      chars.push_back('\0');
    chars.push_back('\0');
    chars[chars.size() - 2] = c;
    return *this;
  }

  String& operator+=(const String& other)
  {
    const Size n = other.size();
    for (Size i = 0; i < n; ++i)
      *this += other[i];
    return *this;
  }

  friend bool operator==(const String& a, const String& b)
  {
    return a.chars == b.chars;
  }

  friend bool operator!=(const String& a, const String& b) { return !(a == b); }

  friend std::ostream& operator<<(std::ostream& stream, const String& value)
  {
    return stream << value.c_str();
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

  // В стеке знаки ~ и # обозначают унарные минус и плюс.
  static int priority(char op)
  {
    if (op == '~' || op == '#') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
  }

  static String operation(char op)
  {
    if (op == '~') return "u-";
    if (op == '#') return "u+";
    String token;
    token += op;
    return token;
  }

  static constexpr int maxInt = static_cast<int>(~0u >> 1);
  static constexpr int minInt = -maxInt - 1;

  static int checked(long long value)
  {
    if (value < minInt || value > maxInt)
      throw OverflowError("Результат не помещается в int");
    return static_cast<int>(value);
  }

  static int readNumber(const String& token, bool negative)
  {
    long long value = 0;
    for (Size i = 0; i < token.size(); ++i)
    {
      value = value * 10 + (token[i] - '0');
      if (value > -static_cast<long long>(minInt))
        throw OverflowError("Слишком большое число");
    }
    return checked(negative ? -value : value);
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
          throw InputError("Деление на ноль");
        return checked(left / right);
      default: throw InputError("Неизвестная операция");
    }
  }

public:
  static Queue<String> Translate(const String& expression)
  {
    Queue<String> result;
    Stack<char> operations;
    bool needOperand = true;

    for (Size i = 0; i < expression.size(); )
    {
      const char c = expression[i++];
      if (c == ' ' || (c >= '\t' && c <= '\r'))
        continue;

      if (digit(c) || letter(c))
      {
        if (!needOperand)
          throw InputError("Между операндами пропущен знак операции");
        String token;
        token += c;
        if (digit(c))
          while (i < expression.size() && digit(expression[i]))
            token += expression[i++];
        result.enqueue(token);
        needOperand = false;
      }
      else if (c == '(')
      {
        if (!needOperand)
          throw InputError("Перед скобкой пропущен знак операции");
        operations.push('(');
      }
      else if (c == ')')
      {
        if (needOperand)
          throw InputError("Перед закрывающей скобкой нет операнда");
        while (!operations.empty() && operations.top() != '(')
          result.enqueue(operation(operations.pop()));
        if (operations.empty())
          throw InputError("Нет открывающей скобки");
        operations.pop();
      }
      else
      {
        if (c != '+' && c != '-' && c != '*' && c != '/')
          throw InputError("Недопустимый символ");

        // Знак в начале выражения или после операции относится к одному аргументу.
        if (needOperand)
        {
          if (c != '+' && c != '-')
            throw InputError("Нет левого операнда");
          operations.push(c == '-' ? '~' : '#');
          continue;
        }
        while (!operations.empty() && priority(operations.top()) >= priority(c))
          result.enqueue(operation(operations.pop()));
        operations.push(c);
        needOperand = true;
      }
    }

    if (needOperand)
      throw InputError("Ожидался операнд");
    while (!operations.empty())
    {
      if (operations.top() == '(')
        throw InputError("Нет закрывающей скобки");
      result.enqueue(operation(operations.pop()));
    }
    return result;
  }

  static String ToRPN(const String& expression)
  {
    auto tokens = Translate(expression);
    String text;
    while (!tokens.empty())
    {
      if (!text.empty())
        text += ' ';
      text += tokens.dequeue();
    }
    return text;
  }

  struct Variable
  {
    char name;
    int value;
  };

  template<class Variables>
  static bool FindVariable(const Variables& vars, char symbol, int& result)
  {
    for (const auto& [name, value] : vars)
    {
      if (name == symbol)
      {
        result = value;
        return true;
      }
    }
    return false;
  }

  // Выражение может содержать 52 разные латинские буквы.
  template<class Variables = Variable[52]>
  static int Evaluate(const String& expression, const Variables& vars = {})
  {
    auto tokens = Translate(expression);
    Stack<int> values;
    while (!tokens.empty())
    {
      const String token = tokens.dequeue();
      if (digit(token[0]))
      {
        const bool negative = !tokens.empty() && tokens.front() == "u-";
        if (negative)
          tokens.dequeue();
        values.push(readNumber(token, negative));
      }
      else if (token == "u-" || token == "u+")
      {
        if (token == "u-")
          values.push(checked(-static_cast<long long>(values.pop())));
      }
      else if (letter(token[0]))
      {
        int value;
        if (!FindVariable(vars, token[0], value))
          throw InputError("Не задано значение переменной");
        values.push(value);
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
