add-symbol-file ./build/bootblock
add-symbol-file ./build/task1
add-symbol-file ./build/task2
add-symbol-file ./build/task3
add-symbol-file ./build/task4
#set confirm off
#set disassemble-next-line auto	# 调试汇编时自动输出下一行的汇编代码
#set output-radix 16				# 设置gdb的数字输出格式为16
b main
