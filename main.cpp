/**
# @File     : main.cpp
# @Author   : jade
# @Date     : 2025/7/31 11:01
# @Email    : jadehh@1ive.com
# @Software : Samples
# @Desc     : main.cpp
*/
#include <seccomp.h>
#include <unistd.h>
#include <iostream>
int main(const int argc, char* argv[])
{
    std::cout << "Starting seccomp demo..." << std::endl;

    // 1. 初始化seccomp过滤器
    // SCMP_ACT_KILL表示默认杀死违规进程
    scmp_filter_ctx ctx = seccomp_init(SCMP_ACT_KILL);
    if (ctx == nullptr) {
        std::cerr << "Failed to initialize seccomp" << std::endl;
        return 1;
    }

    // 2. 添加允许的系统调用（白名单模式）
    // 只允许最基本的几个系统调用
    seccomp_rule_add(ctx, SCMP_ACT_ALLOW, SCMP_SYS(exit), 0);
    seccomp_rule_add(ctx, SCMP_ACT_ALLOW, SCMP_SYS(exit_group), 0);
    seccomp_rule_add(ctx, SCMP_ACT_ALLOW, SCMP_SYS(read), 0);
    seccomp_rule_add(ctx, SCMP_ACT_ALLOW, SCMP_SYS(write), 0);
    seccomp_rule_add(ctx, SCMP_ACT_ALLOW, SCMP_SYS(brk), 0);

    // 3. 加载过滤器
    if (seccomp_load(ctx) != 0) {
        std::cerr << "Failed to load seccomp filter" << std::endl;
        seccomp_release(ctx);
        return 1;
    }

    std::cout << "Seccomp filter loaded successfully!" << std::endl;
    std::cout << "Try to get process ID (this will be blocked)..." << std::endl;

    // 4. 尝试一个会被阻止的系统调用
    // getpid()不在白名单中，所以会被阻止
    pid_t pid = getpid();

    // 这行代码永远不会执行，因为getpid()会被阻止
    std::cout << "My PID is: " << pid << std::endl;

    // 清理资源
    seccomp_release(ctx);
    return 0;
}