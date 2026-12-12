# m5stack-cores3-se-esp32-s3-nofrendo
[WIP] My fork of nofrendo on M5Stack CoreS3 SE ESP32-S3, based on espzav/esp32-nesemu

## TODO
* If using gamepad3, be careful about ECHO_TASK_STACK_SIZE, don't be too large   
https://github.com/weimingtom/m5stack-cores3-se-esp32-s3-nofrendo/blob/master/esp32-nesemu/components/esp_nes/m5_cores3_gamepad3.cpp#L200  
```
我好像又能跑通m5stack m5faces gamepad3了。之前失败的原因不清楚，有可能我把freertos的线程的
任务堆栈设置得太大了（这个数值设置太小的话会ESP32重启，太大的话无法读取按键），
官方示例不会出现这种问题因为官方不会把这个逻辑放在线程里，
但我需要对接到其他代码里面只能这样做（这样对接的话改动会很少）
```

* You can use Faces3Validation\main\main.cpp to test, the toppest #if 0 is the official demo code, you can reopen it.       
https://github.com/weimingtom/m5stack-cores3-se-esp32-s3-nofrendo/blob/master/Faces3Validation/main/main.cpp#L12    
```
D:\Espressif\frameworks\Faces3Validation\main\main.cpp
D:\Espressif\frameworks\esp32-nesemu\components\esp_nes
```

* You can use flash.txt to upload nes rom files     
https://github.com/weimingtom/m5stack-cores3-se-esp32-s3-nofrendo/blob/master/esp32-nesemu/flash.txt   
