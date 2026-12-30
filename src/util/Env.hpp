#pragma once

#include <cstdlib>
#include <string>

// Ortam değişkenini okur; tanımlı değilse ya da boşsa varsayılanı döner
inline std::string envOr(const char *name, const std::string &fallback)
{
    const char *value = std::getenv(name);
    return (value && *value) ? std::string(value) : fallback;
}

// Panelin (dashboard) adresi: yalnızca bu kaynak CORS ile izinlidir
inline std::string corsOrigin()
{
    return envOr("AINEXTUS_CORS_ORIGIN", "http://localhost:3000");
}
