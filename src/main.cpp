#include <iostream>
#include <rtl-sdr.h>

int main() 
{ 
    std:: cout << "First SDR Test!" << std::endl;

    // check for available device
    uint32_t device_count = rtlsdr_get_device_count();
    if (device_count == 0 ) {
        std::cerr << "ERROR : No devices found :( " << std::endl;
        return 1;
    }

    std::cout << "Found " << device_count << "Supported devices" << std::endl;
    std::cout << "Device name: " << rtlsdr_get_device_name(0) << std::endl;

    // Open the device
    
    //safely create dev variable
    rtlsdr_dev_t *dev = nullptr;
    if (rtlsdr_open(&dev,0) < 0) {
        std::cerr << "ERROR: Failed to open device." << std::endl;
        return 1;
    }
    std::cerr << "Device Opened!" << std::endl;

    // Configure Device
    // lets try and listen to 98.9 WFM
    uint32_t target_freq = 107100000; //107.1 MHz
    int sample_rate = 2048000; //2.048 Mega-samples per second

    if (rtlsdr_set_sample_rate(dev, sample_rate) < 0)
    {
        std::cerr << "ERROR: Failed to set sample rate" << std::endl;

    }else{
        std::cout << "Sample Rate set to: " << sample_rate << " Hz" << std::endl;
    }

    if (rtlsdr_set_center_freq(dev, target_freq) < 0) {
        std::cerr << "Failed to set center frequency" << std::endl;

    } else {
        std::cout << "Successfully tuned to " << target_freq / 1000000.0 << "MHz" << std::endl;

    }

    rtlsdr_close(dev);
    std::cout << "Device closed, test complete" << std::endl;

    return 0;
}