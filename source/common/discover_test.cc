#include<gflags/gflags.h>
#include <memory>
#include "etcd.hpp"
DEFINE_bool(run_mode, false, "false:调试,true:发布");
DEFINE_string(path, "./log.txt", "指定生成的文件路径");
DEFINE_int32(log_level,0, "发布模式下，打印日志的等级");       

DEFINE_string(etcd_host, "http://127.0.0.1","server register address");
DEFINE_string(base_service, "/service", "server monitor base directory");
int main(int argc,char* argv[]) {
    google::ParseCommandLineFlags(&argc,&argv, true);
    init_logger(FLAGS_run_mode,FLAGS_path, FLAGS_log_level);
    std::shared_ptr<Registry> rclient = std::make_shared<Registry>(FLAGS_etcd_host);
    std::string instance_name = "/friend/instance";
    rclient->registry(FLAGS_base_service+instance_name);

    return 0;
}