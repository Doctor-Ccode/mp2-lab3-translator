#ifndef MP2_TRANSLATOR_H
#define MP2_TRANSLATOR_H

#include <algorithm>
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

#endif
