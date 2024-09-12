add-symbol-file ./build/bootblock
#set confirm off
#set disassemble-next-line auto	# 调试汇编时自动输出下一行的汇编代码
#set output-radix 16				# 设置gdb的数字输出格式为16
b main