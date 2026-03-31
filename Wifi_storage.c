/*******************************************************************************
 * @file wifi_storage.c
 * @brief NVM3-based persistent storage for WiFi credentials
 *
 * FIX: Do NOT call nvm3_initDefault() — on Si91x the SDK startup code
 * already initializes nvm3_defaultHandle before main()/app_init() runs.
 * Calling it again hangs forever trying to re-format flash pages.
 * Just use nvm3_defaultHandle directly after a NULL check.
 ******************************************************************************/

#include "wifi_storage.h"
#include "nvm3_default.h"
#include "nvm3.h"
#include <string.h>
#include <stdio.h>

/* ------------------------------------------------------------------ */
bool wifi_storage_init(void)
{
    /*
     * nvm3_defaultHandle is already opened by SDK startup.
     * Just verify it is not NULL before using it.
     */
    if (nvm3_defaultHandle == NULL)
    {
        printf("[NVM3] Handle is NULL — check nvm3_default component in .slcp\n");
        return false;
    }

    printf("[NVM3] Ready (handle: %p)\n", (void *)nvm3_defaultHandle);
    return true;
}

/* ------------------------------------------------------------------ */
bool wifi_storage_save(const char *ssid, const char *pass)
{
    if (ssid == NULL || pass == NULL)
        return false;

    if (strlen(ssid) == 0 || strlen(pass) == 0)
        return false;

    if (strlen(ssid) >= WIFI_MAX_SSID_LEN ||
        strlen(pass) >= WIFI_MAX_PASS_LEN)
        return false;

    if (nvm3_defaultHandle == NULL)
    {
        printf("[NVM3] Not ready\n");
        return false;
    }
    Ecode_t repack = nvm3_repack(nvm3_defaultHandle);
    printf("Repack status: 0x%lx\n", repack);
    Ecode_t rc = nvm3_writeData(nvm3_defaultHandle,
                                WIFI_NVM3_SSID_KEY,
                                ssid, strlen(ssid) + 1);
    if (rc != ECODE_NVM3_OK)
    {
        printf("[NVM3] SSID write failed: 0x%lx\n", rc);
        return false;
    }

    rc = nvm3_writeData(nvm3_defaultHandle,
                        WIFI_NVM3_PASS_KEY,
                        pass, strlen(pass) + 1);
    if (rc != ECODE_NVM3_OK)
    {
        printf("[NVM3] Password write failed: 0x%lx\n", rc);
        return false;
    }

    printf("[NVM3] Saved SSID: %s\n", ssid);
    return true;
}

/* ------------------------------------------------------------------ */
bool wifi_storage_load(char *ssid, char *pass)
{
    if (nvm3_defaultHandle == NULL)
        return false;

    uint32_t type;
    size_t len;

    // ---------- SSID ----------
    if (nvm3_getObjectInfo(nvm3_defaultHandle,
                           WIFI_NVM3_SSID_KEY,
                           &type, &len) != ECODE_NVM3_OK)
    {
        return false;
    }

    if (len >= WIFI_MAX_SSID_LEN)
        len = WIFI_MAX_SSID_LEN - 1;

    nvm3_readData(nvm3_defaultHandle,
                  WIFI_NVM3_SSID_KEY,
                  ssid,
                  len);

    ssid[len] = '\0';

    // ---------- PASSWORD ----------
    if (nvm3_getObjectInfo(nvm3_defaultHandle,
                           WIFI_NVM3_PASS_KEY,
                           &type, &len) != ECODE_NVM3_OK)
    {
        return false;
    }

    if (len >= WIFI_MAX_PASS_LEN)
        len = WIFI_MAX_PASS_LEN - 1;

    nvm3_readData(nvm3_defaultHandle,
                  WIFI_NVM3_PASS_KEY,
                  pass,
                  len);

    pass[len] = '\0';

    return true;
}
/* ------------------------------------------------------------------ */
bool wifi_storage_has_credentials(void)
{
    if (nvm3_defaultHandle == NULL)
        return false;
    uint32_t type;
    size_t len;
    return nvm3_getObjectInfo(nvm3_defaultHandle,
                              WIFI_NVM3_SSID_KEY, &type, &len) == ECODE_NVM3_OK;
}

/* ------------------------------------------------------------------ */
void wifi_storage_clear(void)
{
    if (nvm3_defaultHandle == NULL)
        return;
    nvm3_deleteObject(nvm3_defaultHandle, WIFI_NVM3_SSID_KEY);
    nvm3_deleteObject(nvm3_defaultHandle, WIFI_NVM3_PASS_KEY);
    printf("[NVM3] Credentials cleared\n");
}