# SQL Parsing Test Results

## Test Query
```sql
SELECT first_name, last_name, email, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY id
```

## Expected Behavior
1. Extract table name: "contact"
2. Query FileMaker_Fields for field names
3. Cache field metadata for future queries
4. Return real column names instead of col1, col2, etc.

## Fixed Issues
1. **Table extraction**: Fixed stop words to properly match "where" keyword
2. **Fallback mechanism**: Added SELECT clause parsing as fallback when table extraction fails
3. **Error handling**: Added fallback when FileMaker_Fields query fails

## Expected Result
```json
{
    "columns": ["first_name", "last_name", "email", "company"],
    "data": [
        ["Alice", "Smith", "alice@test.com", "Acme Corp"],
        ["Bob", "Jones", "bob@test.com", "Globex"]
    ]
}
```

Instead of:
```json
{
    "columns": ["col1", "col2", "col3", "col4"],
    "data": [
        ["Alice", "Smith", "alice@test.com", "Acme Corp"],
        ["Bob", "Jones", "bob@test.com", "Globex"]
    ]
}
```
