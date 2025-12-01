// ifndef - define - endif 是一个比较老的头文件保护符（header guard）
// 通过将头文件内容包裹在一个定义内部，同时对该定义使用预编译指令 ifndef (if not defined)
// 来确保这些内容只会被 include 一次（如果 include 多次则 ifndef 会屏蔽重复 define）
#ifndef LOG_H
#define LOG_H

#endif //LOG_H

// 更现代的头文件保护符是 pragma once 即“只引用一次”的字面声明
#pragma once

void Log(const char* message);
void InitLog();

// 头文件保护符非常重要，可以确保你不会多次引入同一个头文件
// 这种情况非常频繁，尤其是头文件嵌套的情况下，同时引入嵌套的头文件和被嵌套的头文件即会触发该问题