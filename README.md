ESP32-S3串口小灯与按键计数器
1.项目目标：
基于ESP32-S3开发板和Arduino,通过外接按键实现计数与LED状态切换，并通过串口接受命令。
2.所选方向：
电控硬件方向
3.目录结构：
docs/:存放问答记录、接线表、Ai记录及测试记录。
assets/：存放实物接线照片与相关原理图。
firmware/：存放ESP32固件源代码
4.环境版本：
硬件：第三方ESP32-S3开发板 模组标识为S3-N16R8,双Type-C接口  
软件：Arduino IDE 2.3.2
开发板支持包：ESP32 Board Package 3.0.4
开发板配置：
开发板：ESP32S3 Dev Module
USB CDC On Boot:Enabled
Flash Size:16MB
Partition Scheme:Default 4MB with spiffs
端口：COM5
5.安装与编译步骤：
在Arduino IED 中，通过开发板管理器安装ESP32核心包，打开firmware/main.ino源码文件，并进行代码编译。
6.启动与烧录步骤：
用Type-C数据线将ESP32与电脑连接，在IDE的“工具”中选择COM端口和开发板型号，再点击“上传”进行烧录，烧录完成后，打开串口监视器，将波特率设为115200，并进行指令交互。
