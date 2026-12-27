/*
 * Simple C Weather App
 * Gets current weather for Madurai using the free Open-Meteo API.
 * This project uses libcurl to make the internet request.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define CITY "Madurai"
#define WEATHER_URL "https://api.open-meteo.com/v1/forecast?latitude=9.9252&longitude=78.1198&current=temperature_2m,relative_humidity_2m,apparent_temperature,weather_code,wind_speed_10m&timezone=auto"

struct Memory {
    char *data;
    size_t size;
};

/* This function stores the API response in memory. */
size_t save_response(void *contents, size_t size, size_t count, void *user_data) {
    size_t total_size = size * count;
    struct Memory *memory = (struct Memory *)user_data;

    char *new_data = realloc(memory->data, memory->size + total_size + 1);
    if (new_data == NULL) {
        return 0;
    }

    memory->data = new_data;
    memcpy(&(memory->data[memory->size]), contents, total_size);
    memory->size += total_size;
    memory->data[memory->size] = '\0';

    return total_size;
}

/* Gets a number from a simple JSON key-value pair. */
double get_number(const char *json, const char *key) {
    char search_key[80];
    snprintf(search_key, sizeof(search_key), "\"%s\":", key);

    /* Search inside the "current" object, not the units object. */
    const char *current = strstr(json, "\"current\":");
    if (current == NULL) {
        return -9999;
    }

    const char *position = strstr(current, search_key);
    if (position == NULL) {
        return -9999;
    }

    position += strlen(search_key);
    return strtod(position, NULL);
}

/* Converts common weather codes into simple words. */
const char *weather_description(int code) {
    if (code == 0) return "Clear sky";
    if (code == 1 || code == 2) return "Mainly clear / partly cloudy";
    if (code == 3) return "Overcast";
    if (code == 45 || code == 48) return "Fog";
    if (code >= 51 && code <= 67) return "Drizzle or rain";
    if (code >= 71 && code <= 77) return "Snow";
    if (code >= 80 && code <= 82) return "Rain showers";
    if (code >= 95) return "Thunderstorm";
    return "Weather condition unavailable";
}

int main(void) {
    CURL *curl;
    CURLcode result;
    struct Memory response;

    response.data = malloc(1);
    response.size = 0;

    if (response.data == NULL) {
        printf("Could not start the program.\n");
        return 1;
    }
    response.data[0] = '\0';

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl == NULL) {
        printf("weather service not reachable\n");
        free(response.data);
        curl_global_cleanup();
        return 1;
    }

    printf("=================================\n");
    printf("       SIMPLE WEATHER APP\n");
    printf("=================================\n");
    printf("Getting today's weather for %s...\n\n", CITY);

    curl_easy_setopt(curl, CURLOPT_URL, WEATHER_URL);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, save_response);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "FirstYearCWeatherApp/1.0");

    result = curl_easy_perform(curl);

    if (result != CURLE_OK || response.size == 0) {
        printf("weather service not reachable\n");
        printf("Please check your internet connection and try again.\n");
    } else {
        double temperature = get_number(response.data, "temperature_2m");
        double feels_like = get_number(response.data, "apparent_temperature");
        double humidity = get_number(response.data, "relative_humidity_2m");
        double wind_speed = get_number(response.data, "wind_speed_10m");
        double weather_code = get_number(response.data, "weather_code");

        if (temperature == -9999 || weather_code == -9999) {
            printf("weather service not reachable\n");
            printf("The weather data could not be read. Please try again.\n");
        } else {
            printf("City             : %s\n", CITY);
            printf("Temperature      : %.1f C\n", temperature);
            printf("Feels like       : %.1f C\n", feels_like);
            printf("Humidity         : %.0f%%\n", humidity);
            printf("Wind speed       : %.1f km/h\n", wind_speed);
            printf("Weather          : %s\n",
                   weather_description((int)weather_code));
        }
    }

    curl_easy_cleanup(curl);
    curl_global_cleanup();
    free(response.data);

    return 0;
}
