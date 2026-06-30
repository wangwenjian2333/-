#include "calculator.h"
#include <stdlib.h>
#include <string.h>

int calc_v0_add(const char *expr)
{
    if (expr == NULL || strlen(expr) < 3)
        return 0;
    int a = expr[0] - '0';
    int b = expr[2] - '0';
    return a + b;
}

int calc_v1_add_sub(const char *expr)
{
    if (expr == NULL || expr[0] == '\0')
        return 0;
    int sum = expr[0] - '0';
    int i;
    for (i = 1; expr[i] != '\0'; i++)
    {
        if (expr[i] == '+' || expr[i] == '-')
        {
            switch (expr[i])
            {
            case '+': sum = sum + (expr[i + 1] - '0'); break;
            case '-': sum = sum - (expr[i + 1] - '0'); break;
            }
        }
    }
    return sum;
}

int calc_v2_mul_div(const char *expr)
{
    if (expr == NULL || expr[0] == '\0')
        return 0;
    int result = expr[0] - '0';
    int i;
    for (i = 1; expr[i] != '\0'; i++)
    {
        if (expr[i] == '*' || expr[i] == '/')
        {
            switch (expr[i])
            {
            case '*': result = result * (expr[i + 1] - '0'); break;
            case '/': result = result / (expr[i + 1] - '0'); break;
            }
        }
    }
    return result;
}

float calc_v3_precedence(const char *expr)
{
    if (expr == NULL || expr[0] == '\0')
        return 0.0f;
    float fruit = (float)(expr[0] - '0');
    int j;
    for (j = 1; expr[j] != '\0'; j++)
    {
        if (expr[j] == '+')
        {
            if (expr[j + 2] == '*' || expr[j + 2] == '/')
            {
                switch (expr[j + 2])
                {
                case '*': fruit = fruit + (float)(expr[j + 1] - '0') * (float)(expr[j + 3] - '0'); break;
                case '/': fruit = fruit + (float)(expr[j + 1] - '0') / (float)(expr[j + 3] - '0'); break;
                }
            }
            else
            {
                fruit = fruit + (expr[j + 1] - '0');
            }
        }
        else if (expr[j] == '-')
        {
            if (expr[j + 2] == '*' || expr[j + 2] == '/')
            {
                switch (expr[j + 2])
                {
                case '*': fruit = fruit - (float)(expr[j + 1] - '0') * (float)(expr[j + 3] - '0'); break;
                case '/': fruit = fruit - (float)(expr[j + 1] - '0') / (float)(expr[j + 3] - '0'); break;
                }
            }
            else
            {
                fruit = fruit - (expr[j + 1] - '0');
            }
        }
    }
    return fruit;
}

int calc_get_operand(const char **pp, double *out)
{
    if (pp == NULL || *pp == NULL || out == NULL)
        return -1;

    const char *p = *pp;
    char buffer[20];
    int i = 0;

    if (!(*p >= '0' && *p <= '9'))
        return -1;

    while ((*p >= '0' && *p <= '9') || *p == '.')
    {
        buffer[i++] = *p++;
    }
    buffer[i] = '\0';
    *out = atof(buffer);
    *pp = p;
    return 0;
}

double calc_v4_evaluate(const char *expr)
{
    if (expr == NULL || expr[0] == '\0')
        return 0.0;

    /* Work on a mutable copy */
    char buf[256];
    strncpy(buf, expr, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    const char *p = buf;
    char op[20];
    int i = 0, j = 0, k = 0;
    double temp, operand[20], result;

    while (*p != '\0')
    {
        if (*p >= '0' && *p <= '9')
        {
            calc_get_operand(&p, &temp);
            operand[j++] = temp;
            continue;
        }
        else if (*p == '+' || *p == '-')
        {
            op[k++] = *p;
        }
        else if (*p == '*')
        {
            p++;
            calc_get_operand(&p, &temp);
            operand[j - 1] *= temp;
            continue;
        }
        else if (*p == '/')
        {
            p++;
            calc_get_operand(&p, &temp);
            operand[j - 1] /= temp;
            continue;
        }
        p++;
    }

    result = operand[0];
    for (i = 0; i < k; i++)
    {
        switch (op[i])
        {
        case '+':
            result += operand[i + 1];
            break;
        case '-':
            result -= operand[i + 1];
            break;
        }
    }
    return result;
}
