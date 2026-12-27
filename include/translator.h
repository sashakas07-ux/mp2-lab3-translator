#ifndef TRANSLATOR_H
#define TRANSLATOR_H

#include <cctype>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>

template <typename T>
class Vector {
private:
    T* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;

public:
    Vector() = default;

    explicit Vector(size_t count, const T& value = T())
            : data_(count > 0 ? new T[count] : nullptr),
              size_(count),
              capacity_(count) {
        try {
            for (size_t i = 0; i < count; ++i) {
                data_[i] = value;
            }
        } catch (...) {
            delete[] data_;
            throw;
        }
    }

    Vector(std::initializer_list<T> init)
            : data_(init.size() > 0 ? new T[init.size()] : nullptr),
              size_(init.size()),
              capacity_(init.size()) {
        size_t i = 0;
        try {
            for (const T& v : init) {
                data_[i++] = v;
            }
        } catch (...) {
            delete[] data_;
            throw;
        }
    }

    Vector(const Vector& other)
            : data_(other.size_ > 0 ? new T[other.size_] : nullptr),
              size_(other.size_),
              capacity_(other.size_) {
        try {
            for (size_t i = 0; i < size_; ++i) {
                data_[i] = other.data_[i];
            }
        } catch (...) {
            delete[] data_;
            throw;
        }
    }

    Vector(Vector&& other) noexcept
            : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    ~Vector() {
        delete[] data_;
    }

    void swap(Vector& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            Vector tmp(other);
            swap(tmp);
        }
        return *this;
    }

    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    void reserve(size_t new_cap) {
        if (new_cap <= capacity_) {
            return;
        }
        T* next = new T[new_cap];
        try {
            for (size_t i = 0; i < size_; ++i) {
                next[i] = std::move(data_[i]);
            }
        } catch (...) {
            delete[] next;
            throw;
        }
        delete[] data_;
        data_ = next;
        capacity_ = new_cap;
    }

    void resize(size_t new_size, const T& value = T()) {
        if (new_size > capacity_) {
            const size_t grown = capacity_ == 0 ? new_size : capacity_ * 2;
            reserve(new_size > grown ? new_size : grown);
        }
        for (size_t i = size_; i < new_size; ++i) {
            data_[i] = value;
        }
        size_ = new_size;
    }

    void push_back(const T& value) {
        if (size_ == capacity_) {
            T copy = value;
            reserve(capacity_ == 0 ? 4 : capacity_ * 2);
            data_[size_++] = std::move(copy);
            return;
        }
        data_[size_++] = value;
    }

    void push_back(T&& value) {
        if (size_ == capacity_) {
            T copy = std::move(value);
            reserve(capacity_ == 0 ? 4 : capacity_ * 2);
            data_[size_++] = std::move(copy);
            return;
        }
        data_[size_++] = std::move(value);
    }

    void pop_back() {
        if (size_ == 0) {
            throw std::out_of_range("Vector is empty");
        }
        --size_;
    }

    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }

    T& at(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Vector index out of range");
        }
        return data_[index];
    }

    const T& at(size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Vector index out of range");
        }
        return data_[index];
    }

    T& front() {
        if (size_ == 0) {
            throw std::out_of_range("Vector is empty");
        }
        return data_[0];
    }

    const T& front() const {
        if (size_ == 0) {
            throw std::out_of_range("Vector is empty");
        }
        return data_[0];
    }

    T& back() {
        if (size_ == 0) {
            throw std::out_of_range("Vector is empty");
        }
        return data_[size_ - 1];
    }

    const T& back() const {
        if (size_ == 0) {
            throw std::out_of_range("Vector is empty");
        }
        return data_[size_ - 1];
    }

    size_t size() const noexcept { return size_; }
    size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }
    void clear() noexcept { size_ = 0; }

    T* begin() noexcept { return data_; }
    const T* begin() const noexcept { return data_; }
    T* end() noexcept { return data_ + size_; }
    const T* end() const noexcept { return data_ + size_; }

    bool operator==(const Vector& other) const {
        if (size_ != other.size_) {
            return false;
        }
        for (size_t i = 0; i < size_; ++i) {
            if (data_[i] != other.data_[i]) {
                return false;
            }
        }
        return true;
    }

    bool operator!=(const Vector& other) const {
        return !(*this == other);
    }
};

template <typename T>
class Stack {
private:
    Vector<T> data_;

public:
    void push(const T& value) { data_.push_back(value); }
    void push(T&& value) { data_.push_back(std::move(value)); }

    void pop() {
        if (data_.empty()) {
            throw std::underflow_error("Stack is empty");
        }
        data_.pop_back();
    }

    T& top() {
        if (data_.empty()) {
            throw std::underflow_error("Stack is empty");
        }
        return data_.back();
    }

    const T& top() const {
        if (data_.empty()) {
            throw std::underflow_error("Stack is empty");
        }
        return data_.back();
    }

    bool empty() const noexcept { return data_.empty(); }
    size_t size() const noexcept { return data_.size(); }
    void clear() noexcept { data_.clear(); }
};

template <typename T>
class CircularQueue {
private:
    Vector<T> buf_;
    size_t head_ = 0;
    size_t tail_ = 0;
    size_t count_ = 0;

    void grow() {
        const size_t old_cap = buf_.size();
        const size_t new_cap = old_cap == 0 ? 4 : old_cap * 2;
        Vector<T> next(new_cap);
        for (size_t i = 0; i < count_; ++i) {
            next[i] = std::move(buf_[(head_ + i) % old_cap]);
        }
        buf_ = std::move(next);
        head_ = 0;
        tail_ = count_;
    }

public:
    explicit CircularQueue(size_t initial_capacity = 4)
            : buf_(initial_capacity == 0 ? 4 : initial_capacity) {}

    CircularQueue(const CircularQueue&) = default;
    CircularQueue& operator=(const CircularQueue&) = default;

    CircularQueue(CircularQueue&& other) noexcept
            : buf_(std::move(other.buf_)),
            head_(other.head_),
    tail_(other.tail_),
    count_(other.count_) {
        other.head_ = 0;
        other.tail_ = 0;
        other.count_ = 0;
    }

    CircularQueue& operator=(CircularQueue&& other) noexcept {
        if (this != &other) {
            buf_ = std::move(other.buf_);
            head_ = other.head_;
            tail_ = other.tail_;
            count_ = other.count_;
            other.head_ = 0;
            other.tail_ = 0;
            other.count_ = 0;
        }
        return *this;
    }

    void push(const T& value) {
        if (count_ == buf_.size()) {
            T copy = value;
            grow();
            buf_[tail_] = std::move(copy);
        } else {
            buf_[tail_] = value;
        }
        tail_ = (tail_ + 1) % buf_.size();
        ++count_;
    }

    void push(T&& value) {
        if (count_ == buf_.size()) {
            T copy = std::move(value);
            grow();
            buf_[tail_] = std::move(copy);
        } else {
            buf_[tail_] = std::move(value);
        }
        tail_ = (tail_ + 1) % buf_.size();
        ++count_;
    }

    void pop() {
        if (empty()) {
            throw std::underflow_error("Queue is empty");
        }
        head_ = (head_ + 1) % buf_.size();
        --count_;
    }

    T& front() {
        if (empty()) {
            throw std::underflow_error("Queue is empty");
        }
        return buf_[head_];
    }

    const T& front() const {
        if (empty()) {
            throw std::underflow_error("Queue is empty");
        }
        return buf_[head_];
    }

    T& back() {
        if (empty()) {
            throw std::underflow_error("Queue is empty");
        }
        return buf_[(tail_ + buf_.size() - 1) % buf_.size()];
    }

    const T& back() const {
        if (empty()) {
            throw std::underflow_error("Queue is empty");
        }
        return buf_[(tail_ + buf_.size() - 1) % buf_.size()];
    }

    bool empty() const noexcept { return count_ == 0; }
    size_t size() const noexcept { return count_; }
    size_t capacity() const noexcept { return buf_.size(); }
    void clear() noexcept {
        head_ = 0;
        tail_ = 0;
        count_ = 0;
    }
};

template <typename T>
class StackQueue {
private:
    mutable Stack<T> in_;
    mutable Stack<T> out_;

    void transfer() const {
        while (!in_.empty()) {
            out_.push(std::move(in_.top()));
            in_.pop();
        }
    }

public:
    void push(const T& value) { in_.push(value); }
    void push(T&& value) { in_.push(std::move(value)); }

    void pop() {
        if (empty()) {
            throw std::underflow_error("Queue is empty");
        }
        if (out_.empty()) {
            transfer();
        }
        out_.pop();
    }

    T& front() {
        if (empty()) {
            throw std::underflow_error("Queue is empty");
        }
        if (out_.empty()) {
            transfer();
        }
        return out_.top();
    }

    const T& front() const {
        if (empty()) {
            throw std::underflow_error("Queue is empty");
        }
        if (out_.empty()) {
            transfer();
        }
        return out_.top();
    }

    bool empty() const noexcept { return in_.empty() && out_.empty(); }
    size_t size() const noexcept { return in_.size() + out_.size(); }
    void clear() noexcept {
        in_.clear();
        out_.clear();
    }
};

template <typename T>
using Queue = CircularQueue<T>;

class translator {
private:
    enum class TokenType {
        Number,
        Variable,
        Operator,
        UnaryMinus,
        LParen,
        RParen
    };

    struct Token {
        TokenType type = TokenType::Number;
        std::string text;
        double number = 0.0;
    };

    std::string infix_;
    Vector<Token> postfix_;

    static int priority(const Token& tok) {
        if (tok.type == TokenType::UnaryMinus) {
            return 3;
        }
        if (tok.type == TokenType::Operator) {
            if (tok.text == "*" || tok.text == "/") {
                return 2;
            }
            if (tok.text == "+" || tok.text == "-") {
                return 1;
            }
        }
        return 0;
    }

    static Vector<Token> tokenize(const std::string& expr) {
        Vector<Token> tokens;
        bool expect_operand = true;
        bool allow_unary = true;
        int paren_balance = 0;

        size_t i = 0;
        while (i < expr.size()) {
            const unsigned char ch = static_cast<unsigned char>(expr[i]);
            if (std::isspace(ch)) {
                ++i;
                continue;
            }

            if (std::isdigit(ch) || ch == '.') {
                if (!expect_operand) {
                    throw std::invalid_argument("Missing operator before number");
                }
                const size_t start = i;
                bool has_dot = false;
                bool has_digit = false;
                while (i < expr.size()) {
                    const unsigned char cur = static_cast<unsigned char>(expr[i]);
                    if (std::isdigit(cur)) {
                        has_digit = true;
                        ++i;
                    } else if (cur == '.') {
                        if (has_dot) {
                            throw std::invalid_argument("Invalid number format");
                        }
                        has_dot = true;
                        ++i;
                    } else {
                        break;
                    }
                }
                if (!has_digit) {
                    throw std::invalid_argument("Invalid number literal");
                }
                const std::string num_str = expr.substr(start, i - start);
                tokens.push_back({TokenType::Number, num_str, std::stod(num_str)});
                expect_operand = false;
                allow_unary = false;
            } else if (std::isalpha(ch) || ch == '_') {
                if (!expect_operand) {
                    throw std::invalid_argument("Missing operator before variable");
                }
                const size_t start = i;
                while (i < expr.size()) {
                    const unsigned char cur = static_cast<unsigned char>(expr[i]);
                    if (std::isalnum(cur) || cur == '_') {
                        ++i;
                    } else {
                        break;
                    }
                }
                tokens.push_back({TokenType::Variable, expr.substr(start, i - start), 0.0});
                expect_operand = false;
                allow_unary = false;
            } else if (ch == '(') {
                if (!expect_operand) {
                    throw std::invalid_argument("Missing operator before '('");
                }
                tokens.push_back({TokenType::LParen, "(", 0.0});
                ++paren_balance;
                expect_operand = true;
                allow_unary = true;
                ++i;
            } else if (ch == ')') {
                if (expect_operand) {
                    throw std::invalid_argument("Unexpected ')'");
                }
                --paren_balance;
                if (paren_balance < 0) {
                    throw std::invalid_argument("Unmatched closing parenthesis");
                }
                tokens.push_back({TokenType::RParen, ")", 0.0});
                expect_operand = false;
                allow_unary = false;
                ++i;
            } else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
                if (expect_operand) {
                    if (ch == '-' && allow_unary) {
                        tokens.push_back({TokenType::UnaryMinus, "~", 0.0});
                        expect_operand = true;
                        allow_unary = false;
                        ++i;
                    } else {
                        throw std::invalid_argument("Unexpected operator");
                    }
                } else {
                    tokens.push_back({TokenType::Operator, std::string(1, static_cast<char>(ch)), 0.0});
                    expect_operand = true;
                    allow_unary = false;
                    ++i;
                }
            } else {
                throw std::invalid_argument("Invalid character in expression");
            }
        }

        if (tokens.empty()) {
            throw std::invalid_argument("Empty expression");
        }
        if (expect_operand) {
            throw std::invalid_argument("Expression ends with an operator");
        }
        if (paren_balance != 0) {
            throw std::invalid_argument("Unmatched opening parenthesis");
        }
        return tokens;
    }

    static Vector<Token> toPostfix(const Vector<Token>& tokens) {
        Stack<Token> ops;
        CircularQueue<Token> out_queue;

        for (const Token& tok : tokens) {
            switch (tok.type) {
                case TokenType::Number:
                case TokenType::Variable:
                    out_queue.push(tok);
                    break;
                case TokenType::LParen:
                    ops.push(tok);
                    break;
                case TokenType::RParen:
                    while (!ops.empty() && ops.top().type != TokenType::LParen) {
                        out_queue.push(ops.top());
                        ops.pop();
                    }
                    ops.pop();
                    break;
                case TokenType::UnaryMinus:
                    while (!ops.empty() && ops.top().type != TokenType::LParen &&
                           priority(ops.top()) > priority(tok)) {
                        out_queue.push(ops.top());
                        ops.pop();
                    }
                    ops.push(tok);
                    break;
                case TokenType::Operator:
                    while (!ops.empty() && ops.top().type != TokenType::LParen &&
                           priority(ops.top()) >= priority(tok)) {
                        out_queue.push(ops.top());
                        ops.pop();
                    }
                    ops.push(tok);
                    break;
            }
        }

        while (!ops.empty()) {
            out_queue.push(ops.top());
            ops.pop();
        }

        Vector<Token> postfix;
        while (!out_queue.empty()) {
            postfix.push_back(out_queue.front());
            out_queue.pop();
        }
        return postfix;
    }

public:
    translator() = default;

    explicit translator(const std::string& expr) {
        setExpression(expr);
    }

    void setExpression(const std::string& expr) {
        Vector<Token> tokens = tokenize(expr);
        Vector<Token> postfix = toPostfix(tokens);
        infix_ = expr;
        postfix_ = std::move(postfix);
    }

    const std::string& getInfix() const noexcept {
        return infix_;
    }

    std::string getPostfix() const {
        std::string result;
        for (size_t i = 0; i < postfix_.size(); ++i) {
            if (i > 0) {
                result += ' ';
            }
            result += postfix_[i].text;
        }
        return result;
    }

    Vector<std::string> getVariables() const {
        Vector<std::string> vars;
        for (const Token& tok : postfix_) {
            if (tok.type == TokenType::Variable) {
                bool exists = false;
                for (const std::string& v : vars) {
                    if (v == tok.text) {
                        exists = true;
                        break;
                    }
                }
                if (!exists) {
                    vars.push_back(tok.text);
                }
            }
        }
        return vars;
    }

    double calculate() const {
        return calculate({});
    }

    double calculate(const std::map<std::string, double>& values) const {
        if (postfix_.empty()) {
            throw std::invalid_argument("Empty expression");
        }

        Stack<double> st;
        for (const Token& tok : postfix_) {
            if (tok.type == TokenType::Number) {
                st.push(tok.number);
            } else if (tok.type == TokenType::Variable) {
                auto it = values.find(tok.text);
                if (it == values.end()) {
                    throw std::invalid_argument("Missing value for variable: " + tok.text);
                }
                st.push(it->second);
            } else if (tok.type == TokenType::UnaryMinus) {
                if (st.empty()) {
                    throw std::runtime_error("Invalid postfix expression");
                }
                const double x = st.top();
                st.pop();
                st.push(-x);
            } else if (tok.type == TokenType::Operator) {
                if (st.size() < 2) {
                    throw std::runtime_error("Invalid postfix expression");
                }
                const double rhs = st.top();
                st.pop();
                const double lhs = st.top();
                st.pop();

                switch (tok.text[0]) {
                    case '+':
                        st.push(lhs + rhs);
                        break;
                    case '-':
                        st.push(lhs - rhs);
                        break;
                    case '*':
                        st.push(lhs * rhs);
                        break;
                    case '/':
                        if (rhs == 0.0) {
                            throw std::runtime_error("Division by zero");
                        }
                        st.push(lhs / rhs);
                        break;
                    default:
                        throw std::runtime_error("Unknown operator");
                }
            }
        }

        if (st.size() != 1) {
            throw std::runtime_error("Invalid postfix expression");
        }
        return st.top();
    }
};

#endif