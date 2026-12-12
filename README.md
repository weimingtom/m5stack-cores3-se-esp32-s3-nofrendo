# m5stack-cores3-se-esp32-s3-nofrendo
[WIP] My fork of nofrendo on M5Stack CoreS3 SE ESP32-S3, based on espzav/esp32-nesemu

## TODO
* If using gamepad3, be careful about ECHO_TASK_STACK_SIZE, don't be too large
https://github.com/weimingtom/m5stack-cores3-se-esp32-s3-nofrendo/blob/master/esp32-nesemu/components/esp_nes/m5_cores3_gamepad3.cpp#L200
* You can use Faces3Validation\main\main.cpp to test, the toppest #if 0 is the official demo code, you can reopen it.     
https://github.com/weimingtom/m5stack-cores3-se-esp32-s3-nofrendo/blob/master/Faces3Validation/main/main.cpp#L12  
```
D:\Espressif\frameworks\Faces3Validation\main\main.cpp
D:\Espressif\frameworks\esp32-nesemu\components\esp_nes
```
* You can use flash.txt to upload nes rom files    
https://github.com/weimingtom/m5stack-cores3-se-esp32-s3-nofrendo/blob/master/esp32-nesemu/flash.txt
