# MimiClaw Demo

This example demonstrates how to run the MimiClaw program on an Open Nextion development board and control the device via touchscreen or the Feishu bot.

Key features include:

* Controlling the color of the LED strip using the touchscreen
* Controlling GPIO switches
* Controlling the color of the LED strip
* Setting up scheduled tasks
* Checking the latest weather

![Preview](./01_preview.jpg)

## Getting Started

Hardware Requirements:

* Open Nextion 3.5-inch development board
* 4-pin switch
* WS2812-compatible LED strip
* 2.4 GHz Wi-Fi router with internet access

Pin Assignment:

| GPIO | Description |
| - | - |
| GPIO 13 | WS2812 LED strip |
| GPIO 38 | 4-pin Switch 1 |
| GPIO 40 | 4-pin Switch 2 |
| GPIO 45 | 4-pin Switch 3 |
| GPIO 48 | 4-pin Switch 4 |

Software Requirements:

* ESP IDF v5.5+
* VSCode text editor + ESP IDF plugin

## How to Use

The installation and usage steps are as follows:

1. Download and install the ESP IDF development environment using EIM (requires version v5.5 or later)

    ![Install ESP IDF](./02_install_esp_idf.png)

2. Download and install VSCode

    ![Install VSCode](./03_install_vscode.png)

3. Install the ESP IDF plugin in VSCode

    ![Install ESP IDF Plugin](./04_install_esp_idf_plugin.png)

4. Register a Feishu account and [configure the Feishu bot](https://www.feishu.cn/content/425524486655)
5. Register an Alibaba Cloud account and [create an API key](https://bailian.console.aliyun.com/#/api-key)
6. Sign up for a Tavily account and [create an API key](https://app.tavily.com/home)
7. Download the sample code, then open the project in VSCode

    ```
    git clone ... mimiclaw_demo

    cd mimiclaw_demo

    code .
    ```

8. Copy the `main/mimi_secrets.h.example` file to `main/mimi_secrets.h`

    ```
    cp main/mimi_secrets.h.example main/mimi_secrets.h
    ```

    ![Secret file](./05_secrets_file.png)

9. Modify the `main/mimi_secrets.h` file

    ```c
    #define MIMI_SECRET_WIFI_SSID       “your-wifi-ssid”
    #define MIMI_SECRET_WIFI_PASS       “your-wifi-password”

    #define MIMI_SECRET_FEISHU_APP_ID   “your-feishu-app-id”
    #define MIMI_SECRET_FEISHU_APP_SECRET   “your-feishu-app-secret”

    #define MIMI_SECRET_API_KEY         “your-aliyun-apikey”
    #define MIMI_SECRET_MODEL           “your-aliyun-model” /* qwen3.5-plus */
    #define MIMI_SECRET_MODEL_PROVIDER  “openai”

    #define MIMI_SECRET_TAVILY_KEY      “your-tavily-apikey”
    ```

10. Connect the computer to Open Nextion using a USB cable
11. Click the Select Flash Method button and choose UART as the flashing mode

    ![Select Flash Method](./06_uart.png)

12. Click the Select Port to Use button and select the flashing port

    ![Select Port to Use](./07_port.png)

13. Click the “Select Espressif Device Target” button and select “esp32s3” as the target

    ![Select Espressif Device Target](./08_target.png)

14. Click the “Build Project” button to build the project

    ![Build Project](./09_build.png)

15. Click the “Flash Device” button to flash the program

    ![Flash Device](./10_flash.png)

16. Click the “Monitor Device” button to view the logs

    ![Monitor Device](./11_monitor.png)

17. Open Feishu Bot; you can now start using MimiClaw's features

    <img src="./12_hello.png" width="250px">

## Select Hardware Model

This project runs by default on the Open Nextion ONX3248G035 model. If your hardware model is ONX2432G028, configuration is required. Follow the steps below:

1. Use the ESP IDF SDK Configuration Editor or the `idf.py menuconfig` command to locate the following option

    ```
    Open Nextion Configuration > Select hardware model
    ```

2. Select hardware model ONX2432G028
3. Rebuild the firmware

## Feature Demo

Controlling GPIO Pins:

<img src="./13_gpio.png" width="250px">

Controlling WS2812 LED Strips:

> You can use the Open Nextion touchscreen to control WS2812 LED strips

<img src="./14_led_strip.png" width="250px">

Creating Scheduled Tasks:

<img src="./15_cron.png" width="250px">

Checking the Weather:

<img src="./16_weather.png" width="250px">

## Reference Links

* [ESP IDF Installation Guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/index.html#installation)
* [VSCode Download Link](https://code.visualstudio.com/)
