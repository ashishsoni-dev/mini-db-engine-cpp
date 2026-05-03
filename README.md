# Mini Database Engine in C++ (CLI)

## About
A command-line based mini database engine built in C++ using file-based storage.  
Supports SQL-like queries, indexing, sorting, and basic transaction handling.

---

## 📂 Project Structure
- db_engine.cpp → Core database engine  
- *.txt → Table data files  

---

## Features
- Supports CREATE, INSERT, SELECT, UPDATE, DELETE  
- Column selection (`SELECT name, age FROM ...`)  
- WHERE filtering (supports multiple conditions using AND)  
- ORDER BY sorting (ASC / DESC)  
- LIMIT results  
- In-memory indexing for fast lookup (`id`)  
- Transaction support:
  - BEGIN  
  - COMMIT  
  - ROLLBACK  
- Clean tabular CLI output  

---

## ⚙️ Tech Stack
- C++  
- STL (vector, unordered_map, stringstream, algorithm)  
- File handling (fstream)  

---

## 🚀 How to Run

1. Compile:
```
g++ db_engine.cpp -o db
```

2. Run:
```
./db
```

---

## 💻 Example Queries
```
CREATE TABLE data

INSERT data 1 Ashish 21 Delhi
INSERT data 2 Rahul 22 Mumbai

SELECT * FROM data
SELECT name, age FROM data

SELECT * FROM data WHERE city=Delhi
SELECT name FROM data WHERE age=21 AND city=Delhi

SELECT * FROM data ORDER BY age
SELECT name FROM data ORDER BY age DESC

SELECT * FROM data ORDER BY age LIMIT 3

BEGIN
INSERT data 3 Amit 23 Pune
ROLLBACK

BEGIN
INSERT data 3 Amit 23 Pune
COMMIT
```

---

## 🧾 Supported Commands
- CREATE TABLE <name> → create table  
- INSERT <table> <id> <name> <age> <city> → insert record  
- SELECT ... → query data  
- UPDATE <table> <id> <field=value> → update record  
- DELETE <table> <id> → delete record  
- BEGIN → start transaction  
- COMMIT → save changes  
- ROLLBACK → discard changes  

---

## 🧠 What I Learned
- How database systems process queries internally  
- Query execution pipeline (parse → filter → sort → output)  
- Indexing for performance optimization  
- Transaction handling using buffering  
- File-based data storage design  

---

## 🔧 Future Improvements
- Add schema and data type validation  
- Persistent indexing  
- Support OR conditions  
- Add GROUP BY and aggregation functions  

---

## Author
Ashish
