## 可用命令
- add {key} {type}    # 添加任务 (filter/gain/delay)
- pop                 # 移除最后一个任务  
- callback {key} {msg} # 发送数据到指定任务
- status              # 显示管道状态
- help                # 显示帮助信息
- quit/exit           # 退出程序

## 示例用法
add 1 filter
add 2 delay
add 3 gain
callback 1 10
status
quit