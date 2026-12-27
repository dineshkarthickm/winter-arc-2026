# Project 2 - Simple Weather App (C)

## What this project does

This is a small console-based weather app written in C. It gets the current weather for **Madurai** from the free Open-Meteo weather API and displays:

- Temperature
- Feels-like temperature
- Humidity
- Wind speed
- Weather condition

If the internet is unavailable or the service cannot be reached, the program displays:

`weather service not reachable`

## What I learned

The main new concept in this project is **getting data from the internet using an API**.

I also practised:
- C functions
- Structures
- Strings and dynamic memory
- Checking errors
- Displaying values returned by an API

## API used

[Open-Meteo Weather Forecast API](https://open-meteo.com/en/docs)

The app uses the API's current weather values. No API key is required for normal non-commercial use. The location coordinates are written near the top of `weather.c`. They can be changed to use another city.

## Requirements

- A C compiler such as GCC
- libcurl development files
- Internet connection

## How to compile and run

### Ubuntu / Debian

Install the required tools:

```bash
sudo apt update
sudo apt install gcc libcurl4-openssl-dev
```

Open a terminal inside this folder and compile:

```bash
gcc weather.c -o weather $(pkg-config --cflags --libs libcurl)
```

Run:

```bash
./weather
```

### Windows

Use a GCC environment that includes the libcurl development library. Configure its include and library paths, then compile and link with libcurl.

## Beginner note

The city is set to Madurai in this first version. The latitude and longitude are stored in the API URL near the top of `weather.c`. This keeps the first version small and easy to understand.

## Project status

First beginner version. The program needs an internet connection to get live weather data.
