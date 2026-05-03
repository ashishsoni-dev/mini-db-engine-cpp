Mini Database Engine in C++ (CLI)
Description

A command-line based mini database engine implemented in C++, designed to simulate core database functionalities using file-based storage. The system supports SQL-like operations including data insertion, querying with conditions, sorting, limiting results, and basic transaction management. It also incorporates in-memory indexing for optimized lookups and follows a structured query execution pipeline to process commands efficiently.

Key Concepts Implemented
File-based data storage
Query parsing and execution
Indexing for performance optimization
Transaction handling using buffering
Structured execution pipeline
Features
Command-line interface for database operations
File-based table storage using .txt files
SQL-like command support:
CREATE TABLE
INSERT
SELECT
UPDATE
DELETE
Column selection (SELECT name, age FROM ...)
Conditional filtering using WHERE (supports multiple conditions with AND)
Sorting with ORDER BY (ascending and descending)
Result limiting using LIMIT
In-memory indexing for fast lookup on id
Basic transaction support:
BEGIN
COMMIT
ROLLBACK
Clean, formatted tabular output
Example Queries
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
Project Structure
main.cpp — Core implementation
Table files (.txt) — Store records for each table
In-memory index (unordered_map) — Enables fast lookups for WHERE id=...
How It Works
Data Storage

Each table is stored as a text file with records in the format:

id,name,age,city
Query Processing
Input command is parsed using stringstream
Query components are extracted (SELECT, WHERE, ORDER BY, LIMIT)
Records are loaded into memory
Filtering is applied
Results are sorted (if required)
Limit is applied
Output is formatted and displayed
Indexing

An in-memory index is maintained using:

unordered_map<string, string>

This allows efficient lookup for queries such as:

WHERE id=...
Transactions
BEGIN starts a transaction
Operations are stored in a temporary buffer
COMMIT writes buffered changes to file
ROLLBACK discards buffered changes
Technologies Used
C++
Standard Template Library (STL)
vector
unordered_map
stringstream
algorithm
File handling using fstream
Limitations
No schema or data type enforcement (all values stored as strings)
Index is not persistent across program restarts
Query parser is manually implemented and supports limited SQL syntax
Transactions support only basic operations
No support for joins or advanced SQL features
Learning Outcomes

This project demonstrates:

Implementation of file-based data storage
Design of a query parsing and execution system
Use of STL for efficient data handling
Concept of indexing and performance optimization
Basic transaction management
Understanding of internal database workflows
How to Run
Compile
g++ main.cpp -o main
Run
./main
Author

Ashish
