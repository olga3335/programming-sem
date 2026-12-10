#include <stdio.h>
#include <stdint.h>

// Прототипи функцій
void set_bit(uint32_t *reg, int bit);
void clear_bit(uint32_t *reg, int bit);
void toggle_bit(uint32_t *reg, int bit);
int check_bit(uint32_t reg, int bit);
void print_binary(uint32_t reg);

int main(void) {
    uint32_t gpio_reg = 0U;

    printf("--- Laboratorna robota #4, Zavdannya 2 (Variant 6) ---\n");
    printf("Pochatkovyi stan rehistra:\n");
    print_binary(gpio_reg);

    // 1. Встановити біт 5
    printf("\n[1] Vstanovlennya bita 5:\n");
    set_bit(&gpio_reg, 5);
    print_binary(gpio_reg);

    // 2. Скинути біт 11 (перед цим встановимо його для наочності)
    printf("\n[2] Skydannya bita 11 (poperedno vstanovymo yoho):\n");
    set_bit(&gpio_reg, 11);
    print_binary(gpio_reg);
    clear_bit(&gpio_reg, 11);
    print_binary(gpio_reg);

    // 3. Інвертувати біт 3 (двічі)
    printf("\n[3] Invertuvannya bita 3 (dvichi):\n");
    toggle_bit(&gpio_reg, 3);
    print_binary(gpio_reg);
    toggle_bit(&gpio_reg, 3);
    print_binary(gpio_reg);

    // 4. Перевірити стан біта 8
    printf("\n[4] Perevirka stanu bita 8:\n");
    printf("Stan bita 8 do vstanovlennya: %d\n", check_bit(gpio_reg, 8));
    set_bit(&gpio_reg, 8);
    printf("Stan bita 8 pislya vstanovlennya: %d\n", check_bit(gpio_reg, 8));
    print_binary(gpio_reg);

    return 0;
}

// Допоміжна функція виведення 32 бітів у двійковому форматі (з розбиттям по 4 біти)
void print_binary(uint32_t reg) {
    printf("HEX: 0x%08X\nBIN: ", reg);
    for (int i = 31; i >= 0; i--) {
        int bit = (int)((reg >> i) & 1U);
        printf("%d", bit);
        if (i > 0 && (i % 4) == 0) {
            printf(" ");
        }
    }
    printf("\n");
}

// Примусове встановлення біта в 1 (OR)
void set_bit(uint32_t *reg, int bit) {
    if (reg == NULL || bit < 0 || bit >= 32) {
        return;
    }
    *reg |= (1U << bit);
}

// Примусове скидання біта в 0 (AND з інверсією)
void clear_bit(uint32_t *reg, int bit) {
    if (reg == NULL || bit < 0 || bit >= 32) {
        return;
    }
    *reg &= ~(1U << bit);
}

// Інвертування біта (XOR)
void toggle_bit(uint32_t *reg, int bit) {
    if (reg == NULL || bit < 0 || bit >= 32) {
        return;
    }
    *reg ^= (1U << bit);
}

// Перевірка стану біта (повертає 1 або 0)
int check_bit(uint32_t reg, int bit) {
    if (bit < 0 || bit >= 32) {
        return 0;
    }
    return ((reg & (1U << bit)) != 0U) ? 1 : 0;
}