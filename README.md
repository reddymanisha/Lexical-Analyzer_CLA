# C Lexical Analyzer  
A simple and modular **Lexical Analyzer** implemented in C that identifies tokens such as keywords, identifiers, operators, numbers, literals, and delimiters.  

It scans a given input file (`file.txt`) and prints tokens with proper classification.

---

## 📌 Features  
✔ Detects **keywords**  
✔ Detects **identifiers**  
✔ Handles **integer, float, hex, binary, and octal constants**  
✔ Handles **double operators** (++, <=, ==, &&, etc.)  
✔ Handles **string literals**  
✔ Handles **character literals**  
✔ Handles **delimiters**  
✔ Detailed **error checks** for invalid tokens  
✔ Modular architecture (main.c + token.c + lexical.c)

---

## 📁 Project Structure  
```

/project
│── main.c
│── token.c
│── lexical.c
│── token.h
│── lexical.h
│── file.txt      (input program to scan)
│── output.txt    (optional redirect)

````

---

## 🔧 How It Works  
### `main.c`
- Opens `file.txt`
- Reads characters one by one
- Dispatches handling to the correct token function:
  - `handleIdentifier()`
  - `handleNumber()`
  - `handleOperator()`
  - `handleStringLiteral()`
  - `handleCharacterLiteral()`
  - `handleDelimiter()`

### `token.c`
- Implements full logic for:
  - Identifiers & keywords  
  - Numbers (decimal, hex, octal, binary, float, exponent)  
  - Operator classification  
  - Literal parsing  
  - Error detection  

### `lexical.c`
- Helper functions:
  - `iskeyword()`
  - `isoperator()`
  - `isdelimeter()`
  - `isdoubleoperator()`
- Also stores lists:
  - Keyword list  
  - Operator lists  
  - Delimiter list  

---

## 🧪 Example Input (`file.txt`)
```c
float x = 1.23e+5 + 5;
````

### Example Output

```
Keywords : float
Identifier : x
Operator : =
Double constant : 1.23e+5
Operator : +
Decimal constant : 5
Delimiter : ;
```

---

## ▶️ Compilation & Running

### **Step 1 — Compile**

```sh
gcc *.c*
```

### **Step 2 — Run**

```sh
./a.out
```

---

## ⚠️ Error Handling

The lexer catches:

* Unterminated string literal
* Unterminated character literal
* Invalid numeric formats
* Invalid binary / octal digits
* Invalid exponent formats
* Extra characters after numbers

Example:

```
ERROR : Invalid binary literal (no digits after 0b)
```

---

## 👨‍💻 Author

GADDAM MANISHA

---

## 📄 License

This project is open-source and free to use for academic or personal projects.