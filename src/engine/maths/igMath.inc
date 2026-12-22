int igConvertStringToArray(const char *text, void *values, int count, int size, int isFloat) {
    char separator = 0;
    const char *cursor = text;
    char close = 0;
    int length;
    int index = 0;
    char buffer[512];
    if (text == 0 || values == 0 || count == 0 || size == 0) {
        return 0;
    }
    while (*cursor && isspace(*cursor)) {
        cursor++;
    }
    switch (*cursor) {
    case '(':
        close = ')';
        cursor++;
        break;
    case '<':
        close = '>';
        cursor++;
        break;
    case '[':
        close = ']';
        cursor++;
        break;
    case '{':
        close = '}';
        cursor++;
        break;
    }
    while (count != 0) {
        while (*cursor && isspace(*cursor)) {
            cursor++;
        }
        char first = *cursor;
        if (!isdigit(first) && first != '-' && !(isFloat && first == '.')) {
fail: /* the return every other parse failure of the loop jumps to */
            return 0;
        }
        const char *start = cursor;
        if (*cursor == '-') {
            cursor++;
        }
        if (!isdigit(*cursor) && !(isFloat && *cursor == '.')) {
            goto fail;
        }
        while (*cursor && isdigit(*cursor)) {
            cursor++;
        }
        if (isFloat) {
            if (*cursor == '.') {
                cursor++;
            }
            while (*cursor && isdigit(*cursor)) {
                cursor++;
            }
            if (*cursor == 'e' || *cursor == 'E') {
                cursor++;
                if (*cursor == '+' || *cursor == '-') {
                    cursor++;
                }
                if (!isdigit(*cursor)) {
                    goto fail;
                }
                while (*cursor && isdigit(*cursor)) {
                    cursor++;
                }
            }
        }
        length = cursor - start;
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
        while (*cursor && isspace(*cursor)) {
            cursor++;
        }
        if (count == 0) {
            if (close) {
                if (*cursor != close) {
                    goto fail;
                }
                cursor++;
            }
        } else if (index == 0) {
            switch (*cursor) {
            case ',':
                separator = ',';
                cursor++;
                break;
            }
        } else if (separator) {
            if (*cursor != separator) {
                goto fail;
            }
            cursor++;
        }
        index++;
    }
    return cursor - text;
}
