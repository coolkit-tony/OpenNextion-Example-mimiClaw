# MimiClaw 示例

本示例将演示在 Open Nextion 的开发板上运行 MimiClaw 程序，并通过触控或飞书机器人的方式来控制设备。

主要功能有：

* 使用触摸屏控制灯带的颜色
* 控制 GPIO 开关
* 控制灯带的颜色
* 设置定时任务
* 查询最近天气

![效果演示](./01_preview.jpg)

## 运行准备

硬件要求：

* Open Nextion 3.5 寸开发板
* 4 pin 开关
* 支持 WS2812 的灯带
* 可以访问互联网的 2.4G WiFi 路由器

接线引脚说明：

| GPIO | 描述 |
| - | - |
| GPIO 13 | WS2812 灯带 |
| GPIO 38 | 4 pin 开关 1 |
| GPIO 40 | 4 pin 开关 2 |
| GPIO 45 | 4 pin 开关 3 |
| GPIO 48 | 4 pin 开关 4 |

软件要求：

* ESP IDF v5.5+
* VSCode 文本编辑器 + ESP IDF 插件

## 如何使用

安装及使用步骤如下：

1. 下载并安装 ESP IDF 开发环境，使用 EIM 安装（版本要求 v5.5+）

    ![安装 ESP IDF](./02_install_esp_idf.png)

2. 下载并安装 VSCode

    ![安装 VSCode](./03_install_vscode.png)

3. 在 VSCode 中安装 ESP IDF 插件

    ![安装 ESP IDF 插件](./04_install_esp_idf_plugin.png)

4. 注册飞书账号并[配置飞书机器人](https://www.feishu.cn/content/425524486655)
5. 注册阿里云账号并[创建 API Key](https://bailian.console.aliyun.com/#/api-key)
6. 注册 Tavily 账号并[创建 API Key](https://app.tavily.com/home)
7. 下载示例代码，成功后使用 VSCode 打开项目

    ```
    git clone ... mimiclaw_demo

    cd mimiclaw_demo

    code .
    ```

8. 复制 `main/mimi_secrets.h.example` 文件为 `main/mimi_secrets.h`

    ```
    cp main/mimi_secrets.h.example main/mimi_secrets.h
    ```

    ![密钥文件](./05_secrets_file.png)

9. 修改 `main/mimi_secrets.h` 文件

    ```c
    #define MIMI_SECRET_WIFI_SSID       "your-wifi-ssid"
    #define MIMI_SECRET_WIFI_PASS       "your-wifi-password"

    #define MIMI_SECRET_FEISHU_APP_ID   "your-feishu-app-id"
    #define MIMI_SECRET_FEISHU_APP_SECRET   "your-feishu-app-secret"

    #define MIMI_SECRET_API_KEY         "your-aliyun-apikey"
    #define MIMI_SECRET_MODEL           "your-aliyun-model" /* qwen3.5-plus */
    #define MIMI_SECRET_MODEL_PROVIDER  "openai"

    #define MIMI_SECRET_TAVILY_KEY      "your-tavily-apikey"
    ```

10. 使用 USB 线连接电脑和 Open Nextion
11. 点击 Select Flash Method 按钮，选择烧录模式为 UART

    ![Select Flash Method](./06_uart.png)

12. 点击 Select Port to Use 按钮，选择烧录端口

    ![Select Port to Use](./07_port.png)

13. 点击 Select Espressif Device Target 按钮，选择 Target 为 esp32s3

    ![Select Espressif Device Target](./08_target.png)

14. 点击 Build Project 按钮，构建项目

    ![Build Project](./09_build.png)

15. 点击 Flash Device 按钮，烧录程序

    ![Flash Device](./10_flash.png)

16. 点击 Monitor Device 按钮，查看日志

    ![Monitor Device](./11_monitor.png)

17. 打开飞书机器人，此时可以开始使用 MimiClaw 的功能了

    <img src="./12_hello_CN.jpg" width="250px">

## 修改默认硬件

该项目默认运行在 Open Nextion ONX3248G035 型号上，如果你的硬件型号是 ONX2432G028 则需要进行配置，步骤如下：

1. 使用 ESP IDF 的 SDK Configuration Editor 或 `idf.py menuconfig` 命令找到以下选项

    ```
    Open Nextion Configuration > Select hardware model
    ```

2. 选择硬件型号 ONX2432G028
3. 重新构建固件

## 功能演示

控制 GPIO 引脚：

<img src="./13_gpio_CN.jpg" width="250px">

控制 WS2812 灯带：

> 可以使用 Open Nextion 的触控屏来控制 WS2812 灯带

<img src="./14_led_strip_CN.jpg" width="250px">

创建定时任务：

<img src="./15_cron_CN.jpg" width="250px">

查询天气：

<img src="./16_weather_CN.jpg" width="250px">

## 参考链接

* [ESP IDF 安装教程](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/index.html#installation)
* [VSCode 下载链接](https://code.visualstudio.com/)
