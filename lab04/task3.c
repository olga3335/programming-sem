#include <stdio.h>
#include <stdint.h>

// Прототипи функцій
uint16_t pack_telemetry(uint8_t day, uint8_t month, uint8_t year, uint8_t is_valid);
void unpack_telemetry(uint16_t packed_data, uint8_t *day, uint8_t *month, uint8_t *year, uint8_t *is_valid);

int main(void) {
    uint8_t original_day = 13U;
    uint8_t original_month = 11U;
    uint8_t original_year = 26U;
    uint8_t original_valid = 1U;

    printf("--- Laboratorna robota #4, Zavdannya 3 (Variant 6) ---\n");
    printf("Pochatkovi parametry:\n");
    printf("  Den: %u\n", original_day);
    printf("  Misyats: %u\n", original_month);
    printf("  Rik (vid 2000): %u\n", original_year);
    printf("  Validnist: %u\n", original_valid);

    uint16_t packed_word = pack_telemetry(original_day, original_month, original_year, original_valid);
    printf("\nPakuvannya:\n");
    printf("  Sformovane slovo (HEX): 0x%04X\n", packed_word);

    uint8_t restored_day = 0U;
    uint8_t restored_month = 0U;
    uint8_t restored_year = 0U;
    uint8_t restored_valid = 0U;

    unpack_telemetry(packed_word, &restored_day, &restored_month, &restored_year, &restored_valid);

    printf("\nRozpakuvannya:\n");
    printf("  Vidnovlenyi den: %u\n", restored_day);
    printf("  Vidnovlenyi misyats: %u\n", restored_month);
    printf("  Vidnovlenyi rik: %u\n", restored_year);
    printf("  Vidnovlena validnist: %u\n", restored_valid);

    printf("\nPerevirka:\n");
    if (original_day == restored_day &&
        original_month == restored_month &&
        original_year == restored_year &&
        original_valid == restored_valid) {
        printf("USPISHNO: Vsi parametry povnistyu identychni!\n");
    } else {
        printf("POMYLKA: Parametry ne zbigayutsya!\n");
    }

    return 0;
}

// Функція пакування у 16-бітне слово
uint16_t pack_telemetry(uint8_t day, uint8_t month, uint8_t year, uint8_t is_valid) {
    uint16_t word = 0U;

    word |= (uint16_t)(day & 0x1FU);          // Біти 0..4 (маска 0x1F = 31)
    word |= (uint16_t)((month & 0x0FU) << 5);  // Біти 5..8 (маска 0x0F = 15)
    word |= (uint16_t)((year & 0x3FU) << 9);   // Біти 9..14 (маска 0x3F = 63)
    word |= (uint16_t)((is_valid & 0x01U) << 15); // Біт 15 (прапорець 0..1)

    return word;
}

// Функція розпакування з 16-бітного слова
void unpack_telemetry(uint16_t packed_data, uint8_t *day, uint8_t *month, uint8_t *year, uint8_t *is_valid) {
    if (day != NULL) {
        *day = (uint8_t)(packed_data & 0x1FU);
    }
    if (month != NULL) {
        *month = (uint8_t)((packed_data >> 5) & 0x0FU);
    }
    if (year != NULL) {
        *year = (uint8_t)((packed_data >> 9) & 0x3FU);
    }
    if (is_valid != NULL) {
        *is_valid = (uint8_t)((packed_data >> 15) & 0x01U);
    }
}