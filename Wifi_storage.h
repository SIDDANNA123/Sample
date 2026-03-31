#ifndef WIFI_STORAGE_H
#define WIFI_STORAGE_H

#include <stdint.h>
#include <stdbool.h>

#define WIFI_NVM3_SSID_KEY     0x0001   /* NVM3 key for SSID     */
#define WIFI_NVM3_PASS_KEY     0x0002   /* NVM3 key for Password */
#define WIFI_MAX_SSID_LEN      32
#define WIFI_MAX_PASS_LEN      64

/**
 * @brief  Initialize NVM3 for WiFi credential storage.
 *         Call once from app_init() before any read/write.
 * @retval true  on success
 * @retval false on failure
 */
bool wifi_storage_init(void);

/**
 * @brief  Save SSID and password to NVM3 flash.
 * @param  ssid  Null-terminated SSID string (max 32 chars)
 * @param  pass  Null-terminated password string (max 64 chars)
 * @retval true  on success
 */
bool wifi_storage_save(const char *ssid, const char *pass);

/**
 * @brief  Load SSID and password from NVM3 flash.
 * @param  ssid  Output buffer, at least WIFI_MAX_SSID_LEN bytes
 * @param  pass  Output buffer, at least WIFI_MAX_PASS_LEN bytes
 * @retval true  if valid credentials were found
 * @retval false if no credentials stored yet
 */
bool wifi_storage_load(char *ssid, char *pass);

/**
 * @brief  Check whether credentials have been stored before.
 * @retval true  if NVM3 contains a valid SSID entry
 */
bool wifi_storage_has_credentials(void);
void wifi_storage_clear(void);

#endif /* WIFI_STORAGE_H */