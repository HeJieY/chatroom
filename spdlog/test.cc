#include "../source/common/logger.hpp"
#include<gflags/gflags.h>

DEFINE_bool(run_mode, false, "false:调试,true:发布");
DEFINE_string(path, "./log.txt", "指定生成的文件路径");
DEFINE_int32(log_level,0, "发布模式下，打印日志的等级");       

int main(int argc,char* argv[]) {
    google::ParseCommandLineFlags(&argc,&argv, true);
    init_logger(FLAGS_run_mode,FLAGS_path, FLAGS_log_level);
    LOG_TRACE("你好");
    LOG_INFO("你好{}",32);
    LOG_CRITICAL("你好{}","还行");
    return 0;
}