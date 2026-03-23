#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/sys/printk.h>

/* DeviceTree 별칭 'dht sensor'로부터 센서 디바이스 구조체를 가져옵니다. */
static const struct device *dht_dev = DEVICE_DT_GET(DT_ALIAS(dht0));

int main(void)
{
	/* 1. 센서 장치가 준비되었는지 확인합니다. */
	if (!device_is_ready(dht_dev)) {
		printk("Error: DHT sensor is not ready.\n");
		printk("Please check the overlay file and prj.conf settings.\n");
		return 0;
	}

	printk("✅ Starting the DHT sensor example on the nRF54L15-DK\n");
	printk("----------------------------------------\n");

	while (1) {
		/* 2. 센서로부터 새로운 데이터를 가져옵니다. */
		if (sensor_sample_fetch(dht_dev) != 0) {
			printk("Error: Failed to retrieve sensor data. Please check your connection.\n");
			k_sleep(K_SECONDS(2));
			continue;
		}

		/* 3. 필요한 데이터 채널(온도, 습도)의 값을 읽어옵니다. */
		struct sensor_value temp, humidity;

		sensor_channel_get(dht_dev, SENSOR_CHAN_AMBIENT_TEMP, &temp);
		sensor_channel_get(dht_dev, SENSOR_CHAN_HUMIDITY, &humidity);

		/* 4. 결과를 콘솔에 출력합니다. (sensor_value_to_double 함수 사용) */
		printk("temperature: %.2f C\n", sensor_value_to_double(&temp));
		printk("humidity: %.2f %%\n", sensor_value_to_double(&humidity));
		printk("----------------------------------------\n");

		/* DHT 센서는 응답이 느리므로 최소 2초 이상 대기합니다. */
		k_sleep(K_SECONDS(2));
	}
	return 0;
}