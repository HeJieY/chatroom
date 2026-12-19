#pragma once
/**
 * @file logger.hpp
 * @author HeJieY (2145381080@qq.com)
 * @brief 对spdlog进行二次封装
 * @version 0.1
 * @date 2026-11-30
 *
 * @copyright Copyright (c) 2026
 *
 */
#include <memory>
#include <spdlog/async.h>
#include <spdlog/common.h>
#include <spdlog/logger.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>
#include <string>

inline std::shared_ptr<spdlog::logger> g_default_logger;
/**
 * @brief
 *
 * @param mode: true发布模式，false调试模式
 * @param path: 指定文件里路径
 * @param level: 日志等级
 */
inline void init_logger(bool mode, const std::string &path, int level) {
    if (mode == false) {
        //会将这个名称装入全局，想拿的可以直接get
        g_default_logger = spdlog::stdout_color_mt("default_logger"); // 设置一个同步线程安全的日志
        g_default_logger->set_level((spdlog::level::level_enum)level); // 过滤，低于这个等级不打印输出
        // 大于这个等级的日志，避免停留在spdlog缓冲区直接交给系统缓冲区
        g_default_logger->flush_on(spdlog::level::level_enum::trace);
    }else {
        g_default_logger = spdlog::basic_logger_mt("default_logger", path);
        g_default_logger->set_level((spdlog::level::level_enum)level);
        g_default_logger->flush_on(spdlog::level::level_enum::trace);
    }
    g_default_logger->set_pattern("[%n][%H:%M:%S][%-8l]%v");
    
}
//##的作用是连接可变参数,但如果上层没有提供这一个参数,那么就会导致产生出一个，从而报错
#define LOG_TRACE(format,...) g_default_logger->trace(std::string("[{}:{}]") + format,__FILE__,__LINE__,##__VA_ARGS__)
#define LOG_DEBUG(format,...) g_default_logger->debug(std::string("[{}:{}]") + format,__FILE__,__LINE__,##__VA_ARGS__)
#define LOG_INFO(format,...) g_default_logger->info(std::string("[{}:{}]") + format,__FILE__,__LINE__,##__VA_ARGS__)
#define LOG_WARN(format,...) g_default_logger->debug(std::string("[{}:{}]") + format,__FILE__,__LINE__,##__VA_ARGS__)
#define LOG_ERROR(format,...) g_default_logger->error(std::string("[{}:{}]") + format,__FILE__,__LINE__,##__VA_ARGS__)
#define LOG_CRITICAL(format,...) g_default_logger->critical(std::string("[{}:{}]") + format,__FILE__,__LINE__,##__VA_ARGS__)


