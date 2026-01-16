#pragma once
#include <format>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>
namespace LA {

template <class T> class Vector {
private:
  std::vector<T> vector;

public:
  Vector(int length) : vector(length) {}
  Vector(int length, T element) : vector(length, element) {}
  Vector() : vector() {}
  Vector(std::initializer_list<T> list) : vector(list) {}
  T &operator[](int i) { return vector[i]; }
  T operator[](int i) const { return vector[i]; }
  int length() const { return vector.length(); }
  int size() const { return vector.size(); }
  bool empty() const { return vector.empty(); }

  auto begin() const { return vector.begin(); }
  auto end() const { return vector.end(); }
  auto rbegin() const { return vector.rbegin(); }
  auto rend() const { return vector.rend(); }
};

template <class T> class Matrix {
private:
  Vector<Vector<T>> storage;

  int width, height;

public:
  Matrix(int height, int width, std::initializer_list<T> source = {});
  Matrix(const Matrix<T> &other) = default;
  Matrix(Matrix<T> &&other) = default;
  Matrix<T> &operator=(const Matrix<T> &other) = default;
  Matrix<T> &operator=(Matrix<T> &&other) = default;

  Vector<T> &operator[](int index) { return storage[index]; };
  Vector<T> operator[](int index) const { return storage[index]; }
  Matrix<T> operator+(const Matrix<T> &other) const;
  Matrix<T> operator-(const Matrix<T> &other) const;
  Matrix<T> operator-() const;
  Matrix<T> normalMultiplication(const Matrix<T> &other) const;
  Matrix<T> fastMultipication(const Matrix<T> &other) const;

  bool operator==(const Matrix &other) const;
  friend std::ostream &operator<<(std::ostream target, Matrix<T> source);
};

template <class T>
Matrix<T>::Matrix(int height, int width, std::initializer_list<T> source)
    : width{width}, height{height} {
  if (height * width <= 0)
    throw std::runtime_error("Non-existent matrix");
  storage = Vector<Vector<T>>(height, Vector<T>(width, 0));
  if (source.size() == 0)
    return;
  if (source.size() != height * width)
    throw std::runtime_error("Mismatched size");

  int position = 0;
  for (const T &element : source) {
    storage[position / width][position % width] = element;
    position++;
  }
}

template <class T>
Matrix<T> Matrix<T>::operator+(const Matrix<T> &other) const {
  if (width != other.width) {
    throw std::runtime_error("Mismatched size");
  }
  if (height != other.height) {
    throw std::runtime_error("Mismatched size");
  }
  Matrix<T> result(height, width);
  for (int row = 0; row < height; row++)
    for (int col = 0; col < width; col++)
      result[row][col] = storage[row][col] + other[row][col];

  return result;
}

template <class T>
Matrix<T> Matrix<T>::operator-(const Matrix<T> &other) const {
  if (width != other.width) {
    throw std::runtime_error("Mismatched size");
  }
  if (height != other.height) {
    throw std::runtime_error("Mismatched size");
  }
  Matrix<T> result(height, width);
  for (int row = 0; row < height; row++)
    for (int col = 0; col < width; col++)
      result[row][col] = storage[row][col] - other[row][col];

  return result;
}
template <class T> Matrix<T> Matrix<T>::operator-() const {
  Matrix<T> result(height, width);
  for (int row = 0; row < height; row++)
    for (int col = 0; col < width; col++)
      result[row][col] = -storage[row][col];

  return result;
}

template <class T>
Matrix<T> Matrix<T>::normalMultiplication(const Matrix<T> &other) const {
  if (width != other.height)
    throw std::runtime_error("Mismatched size");

  // Let the matrix multiplication be A * B
  Matrix<T> result(height, other.width);
  for (int ARow = 0; ARow < height; ARow++)
    for (int BCol = 0; BCol < other.width; BCol++)
      for (int index = 0; index < width; index++)
        result[ARow][BCol] += storage[ARow][index] * other.storage[index][BCol];
  return result;
}

template <class T> bool Matrix<T>::operator==(const Matrix &other) const {
  if (width != other.width)
    return false;
  if (height != other.height)
    return false;

  for (int row = 0; row < height; row++)
    for (int col = 0; col < width; col++)
      if (storage[row][col] != other.storage[row][col])
        return false;

  return true;
}
} // namespace LA
