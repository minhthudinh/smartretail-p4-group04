# T04 – String and number utilities (An)

![T04 utilities flowchart](T04-utils.png)

## 1. splitLine(line, separator)
### Pseudocode

    FUNCTION splitLine(line, separator)
        SET result = empty list of strings
        SET current = ""
        FOR each character c in line DO
            IF c == '\r' THEN
                CONTINUE
            END IF
            IF c == separator THEN
                APPEND current to result
                SET current = ""
            ELSE
                APPEND c to current
            END IF
        END FOR
        APPEND current to result
        RETURN result
    END FUNCTION

## 2. toInt(text, value)
### Pseudocode

    FUNCTION toInt(text, value)
        IF text is empty THEN
            RETURN false
        END IF

        SET start = 0
        SET isNegative = false

        IF text[0] == '-' THEN
            SET isNegative = true
            SET start = 1
            IF length of text == 1 THEN
                RETURN false
            END IF
        END IF

        IF (length of text - start) > 9 THEN
            RETURN false
        END IF

        SET temp = 0
        FOR i FROM start TO length of text - 1 DO
            SET c = text[i]
            IF c < '0' OR c > '9' THEN
                RETURN false
            END IF
            SET temp = temp * 10 + (c - '0')
        END FOR

        IF isNegative THEN
            SET value = -temp
        ELSE
            SET value = temp
        END IF
        RETURN true
    END FUNCTION

## 3. toLower(text)
### Pseudocode

    FUNCTION toLower(text)
        SET result = text
        FOR i FROM 0 TO length of result - 1 DO
            IF result[i] >= 'A' AND result[i] <= 'Z' THEN
                SET result[i] = result[i] + 32
            END IF
        END FOR
        RETURN result
    END FUNCTION

## 4. formatMoney(amount)
### Pseudocode

    FUNCTION formatMoney(amount)
        IF amount == 0 THEN
            RETURN "0"
        END IF

        SET isNegative = false
        IF amount < 0 THEN
            SET isNegative = true
            SET amount = -amount
        END IF

        SET digits = ""
        WHILE amount > 0 DO
            SET digitChar = (amount % 10) + '0'
            SET digits = digitChar + digits
            SET amount = amount / 10
        END WHILE

        SET result = ""
        SET count = 0
        FOR i FROM length of digits - 1 DOWNTO 0 DO
            SET result = digits[i] + result
            INCREMENT count
            IF count == 3 AND i > 0 THEN
                SET result = "," + result
                SET count = 0
            END IF
        END FOR

        IF isNegative THEN
            SET result = "-" + result
        END IF
        RETURN result
    END FUNCTION