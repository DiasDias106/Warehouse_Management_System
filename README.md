<h1 align="center">🏭 Warehouse Management System</h1>

<p align="center">
  <i>A console application in C to manage clients, products and sales, with all data persisted in plain-text files.</i>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white" alt="C"/>
  <img src="https://img.shields.io/badge/Interface-CLI-1a1b27?style=for-the-badge&logo=windowsterminal&logoColor=white" alt="CLI"/>
  <img src="https://img.shields.io/badge/Storage-text%20files-F38020?style=for-the-badge" alt="Text files"/>
</p>

---

## 📖 About

**Warehouse Management System** is a menu-driven program written in pure C. It simulates the back office of a small store or warehouse: you register clients and products, record sales, and query everything later. All records are saved to `.txt` files, so data persists between sessions.

## ✨ Features

### 👤 Clients
- Create, list, search, update and delete clients

### 📦 Products
- Create, list, search and delete products (name, ID and quantity)

### 💰 Sales
- Register a sale, linking a client to a product
- List and search sales
- Show the **total of all sales**

### 🧭 Navigation
- A main menu with three sub-menus (**Clients**, **Products**, **Sales**). Enter `-1` in any sub-menu to go back.

## 🚀 Getting Started

### Requirements
- A C compiler (GCC, MinGW or Clang)

### Build & Run
```bash
git clone https://github.com/DiasDias106/Warehouse_Management_System.git
cd Warehouse_Management_System/Warehous_management_project/gestao_armagem_trabalho
gcc main.c -o warehouse
./warehouse        # on Windows: warehouse.exe
```

> Run the executable from inside `gestao_armagem_trabalho/` so it can read and write `clientes.txt`, `produtos.txt` and `vendas.txt`.

## 📁 Project Structure

```
Warehous_management_project/gestao_armagem_trabalho/
├── main.c          # Menus and all CRUD logic (~950 lines)
├── clientes.txt    # Client records
├── produtos.txt    # Product records (Name / ID / Quantity)
└── vendas.txt      # Sales records
```

### Data format example (`produtos.txt`)
```
Nome: pastilhas_de_c4
ID: 1
Quantidade: 30
```

## 🧠 Concepts Practised

- File I/O (`fopen`, `fprintf`, `fscanf`) for persistent storage
- Structs and arrays to model records
- Searching, updating and deleting records stored in text files
- Modular, menu-driven program design

## 📜 License

Distributed under the terms of the [LICENSE](LICENSE) file in this repository.

---

<p align="center">Made by <a href="https://github.com/DiasDias106">Francisco Dias</a></p>
