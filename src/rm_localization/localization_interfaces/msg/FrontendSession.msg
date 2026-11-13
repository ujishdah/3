# 进程身份、重置代次及输入中断与处理失败通知。
uint64 instance_id
uint64 epoch

# 输入中断后等待后端协调重置。
bool reset_required

# 普通处理失败，需要显式重置后才能继续。
bool failed
