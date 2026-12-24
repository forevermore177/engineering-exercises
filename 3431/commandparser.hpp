#pragma once

#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>

// ==================== 异常类定义 ====================

class ParseException : public std::exception {
public:
  ParseException(const std::string& message) : message_(message) {
  }
  const char* what() const noexcept override {
    // to do
    size_t lens = message_.size();
    char* ans = new char[lens + 1];
    for (int i = 0; i < lens; i++) ans[i] = message_[i];
    ans[lens] = '\0';
    return ans;
  }

private:
  std::string message_;
};

// ==================== Parameter 类定义 ====================

class BaseParser {
public:
  virtual ~BaseParser() = default;
  virtual void parse(const std::string& value) = 0;
};

template <typename T>
class Parameter : public BaseParser {
public:
  Parameter(T& parsed_value) : parsed_value_(parsed_value) {
    // not sure
  }

  void parse(const std::string& value) override {
  }  // just an interface

  T* getPtr() const {
    return &parsed_value_;
  }

private:
  T& parsed_value_;
};

template <>
void Parameter<int>::parse(const std::string& value) {
  parsed_value_ = 0;
  for (int i = 0; i < value.size(); i++) {
    parsed_value_ = (10 * parsed_value_) + (value[i] - '0');
  }
}

template <>
void Parameter<std::string>::parse(const std::string& value) {
  parsed_value_ = value;
}

// ==================== AutoParser 类定义 ====================

class AutoParser {
public:
  static AutoParser& getInstance() {
    static AutoParser singleton;
    return singleton;
  }

  template <typename T>
  void bindParameter(const std::string& flag, T* storage) {
    // TODO
    BaseParser* cur = new Parameter<T>(*storage);
    parsers_.insert({flag, cur});
  }

  void clearParameters() {
    // TODO
    while (!parsers_.empty()) {
      auto it = parsers_.begin();
      delete it->second;
      parsers_.erase(it);
    }
  }

  void parse(const std::string& command_body) {
    std::istringstream iss(command_body);
    std::string token;

    while (iss >> token) {
      if (token.empty()) {
        continue;
      }

      // 检查是否是标志（以-开头）
      if (token[0] == '-') {
        current_flag_ = token;
        // 检查是否有对应的参数解析器
        if (parsers_.find(current_flag_) == parsers_.end()) {
          throw ParseException("Unknown flag: " + current_flag_);
        }
      }
      else {
        // 这是参数值
        if (current_flag_.empty()) {
          throw ParseException("Value without flag: " + token);
        }

        // 使用对应的参数解析器解析值
        auto it = parsers_.find(current_flag_);
        if (it != parsers_.end()) {
          it->second->parse(token);
          // 重置当前标志，等待下一个标志
          current_flag_.clear();
        }
      }
    }

    // 检查是否有未处理的标志（即标志后没有值）
    if (!current_flag_.empty()) {
      throw ParseException("Flag without value: " + current_flag_);
    }
  }

  ~AutoParser() {
    clearParameters();
  }

private:
  std::map<std::string, BaseParser*> parsers_;
  std::string current_flag_;

  AutoParser() = default;

  friend class TestAutoParser;  // 允许测试类访问私有成员
};

// ==================== Result 类定义 ====================

class Result {
public:
  virtual ~Result() = default;
};

class RegisterResult : public Result {
public:
  RegisterResult(AutoParser& parser) {
    // TODO
    parser.bindParameter("-name", &name_);
    parser.bindParameter("-password", &password_);
  }

  std::string getName() const {
    return name_;
  }
  int getPassword() const {
    return password_;
  }

private:
  std::string name_;
  int password_;
};

class LoginResult : public Result {
public:
  LoginResult(AutoParser& parser) {
    parser.bindParameter("-name", &name_);
    parser.bindParameter("-password", &password_);
  }

  std::string getName() const {
    return name_;
  }
  int getPassword() const {
    return password_;
  }

private:
  std::string name_;
  int password_;
};

class PasswordResult : public Result {
public:
  PasswordResult(AutoParser& parser) {
    parser.bindParameter("-name", &name_);
    parser.bindParameter("-old", &old_password_);
    parser.bindParameter("-new", &new_password_);
  }

  std::string getName() const {
    return name_;
  }
  int getOldPassword() const {
    return old_password_;
  }
  int getNewPassword() const {
    return new_password_;
  }

private:
  std::string name_;
  int old_password_;
  int new_password_;
};

// ==================== Parser 函数定义 ====================

Result* parseCommandLine(const std::string& commandLine) {
  auto auto_parser = AutoParser::getInstance();

  // 清除之前可能注册的参数
  auto_parser.clearParameters();

  // 解析命令头和命令体
  std::istringstream iss(commandLine);
  std::string header;

  // 读取命令头
  if (!(iss >> header)) {
    throw ParseException("Empty command line");
  }

  // 获取命令体的剩余部分
  std::string command_body;
  if (iss >> std::ws) {  // 跳过可能的空白字符
    std::getline(iss, command_body);
  }

  // 根据命令头创建对应的Result对象
  Result* result = nullptr;

  if (header == "register") {
    result = new RegisterResult(auto_parser);
  }
  else if (header == "login") {
    result = new LoginResult(auto_parser);
  }
  else if (header == "password") {
    result = new PasswordResult(auto_parser);
  }
  else {
    throw ParseException("Unknown command: " + header);
  }

  // 解析命令体
  if (!command_body.empty()) {
    auto_parser.parse(command_body);
  }

  // 返回Result对象
  return result;
}