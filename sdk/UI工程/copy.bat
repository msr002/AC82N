@echo off
chcp 65001

copy .\output\all_image_data.h ..\include_lib\ui_platform\all_image_data.h
copy .\output\all_image_id.h ..\include_lib\ui_platform\all_image_id.h

echo 资源文件拷贝完成，请关闭当前终端
pause