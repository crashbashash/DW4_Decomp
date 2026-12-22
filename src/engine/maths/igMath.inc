int igConvertStringToArray(const char *text, void *values, int count, int size, int isFloat) {
    char separator = 0;
    const char *p = text;
    char close = 0;
    int length;
    int index = 0;
    const char *start;
    char buffer[512];
    if (text == 0 || values == 0 || count == 0 || size == 0) {
        return 0;
    }
    while (*p && isspace(*p)) {
        p++;
    }
    switch (*p) {
    case '(':
        close = ')';
        p++;
        break;
    case '<':
        close = '>';
        p++;
        break;
    case '[':
        close = ']';
        p++;
        break;
    case '{':
        close = '}';
        p++;
        break;
    }
    while (count != 0) {
        while (*p && isspace(*p)) {
            p++;
        }
        char c = *p;
        if (!isdigit(c) && c != '-' && !(isFloat && c == '.')) {
fail: /* the return every other parse failure of the loop jumps to */
            return 0;
        }
        start = p;
        if (*p == '-') {
            p++;
        }
        if (!isdigit(*p) && !(isFloat && *p == '.')) {
            goto fail;
        }
        while (*p && isdigit(*p)) {
            p++;
        }
        if (isFloat) {
            if (*p == '.') {
                p++;
            }
            while (*p && isdigit(*p)) {
                p++;
            }
            if (*p == 'e' || *p == 'E') {
                p++;
                if (*p == '+' || *p == '-') {
                    p++;
                }
                if (!isdigit(*p)) {
                    goto fail;
                }
                while (*p && isdigit(*p)) {
                    p++;
                }
            }
        }
        length = p - start;
        if (length >= 512) {
            goto fail;
        }
        memcpy(buffer, start, length);
        buffer[length] = 0;
        if (isFloat) {
            double value;
            if (sscanf(buffer, "%lg", &value) == 0) {
                goto fail;
            }
            switch (size) {
            case 4:
                *(float *)values = value;
                break;
            case 8:
                *(double *)values = value;
                break;
            default:
                goto fail;
            }
        } else {
            int value;
            if (sscanf(buffer, "%d", &value) == 0) {
                goto fail;
            }
            switch (size) {
            case 1:
                *(char *)values = value;
                break;
            case 2:
                *(short *)values = value;
                break;
            case 4:
                *(int *)values = value;
                break;
            case 8:
                *(long long *)values = value;
                break;
            default:
                goto fail;
            }
        }
        values = (char *)values + size;
        count--;
        while (*p && isspace(*p)) {
            p++;
        }
        if (count == 0) {
            if (close) {
                if (*p != close) {
                    goto fail;
                }
                p++;
            }
        } else if (index == 0) {
            switch (*p) {
            case ',':
                separator = ',';
                p++;
                break;
            }
        } else if (separator) {
            if (*p != separator) {
                goto fail;
            }
            p++;
        }
        index++;
    }
    return p - text;
}
