# Sales Management and Reporting System (AIT101 Group Project)

TODO: one or two sentences on what the system does, in your own words.

## Team and module owners

| Member | Student ID | Module(s) |
|---|---|---|
| TODO | TODO | product.c, utils.c (example) |
| TODO | TODO | cashier.c |
| TODO | TODO | manager.c |
| TODO | TODO | assistant.c |
| TODO | TODO | report.c |

## Build and run

Always compile and run from the project root, because the program opens
`data/products.txt` using a relative path.

    TODO: your gcc command, with every .c file listed
    TODO: how to run it

## Folder layout

    TODO: paste the tree of src/, data/, receipts/, sales_log/
    and one line saying what each folder holds

## Data file formats

- **products.txt**: one product per line, fields `code,name,price`.
  TODO: limits (code length, name length) and what the loader does with a bad line.
- **cashier file**: TODO fields, separator, and what makes the counter number unique.
- **assistant file**: TODO fields and separator.
- **Receipt file**: TODO name format (date, time, counter) and what is inside.
- **Daily sales file** (`sales_log/`): TODO file name and the line format
  (receipt number, date, time, counter, code, name, quantity, unit price, line total).
- **Receipt number**: TODO where the last number is stored.

## Decisions the whole group agreed on

- Calendar week: TODO which day it starts on, and which week a report shows.
- Highest-selling products are ranked by: TODO quantity or revenue.
- Quantity rules: TODO range, and what happens on a bad entry.
- Same product code entered twice: TODO new line or add to the first line.
- Maximum items in one cart: TODO.
- Login: TODO how the Store Manager account is created.
- Line endings: TODO LF or CRLF, one choice for everyone.

## Conventions

- TODO function name prefixes (for example `product_`), and who may edit common.h.
- TODO how and when we commit and push (branches or main).

## Status

| Module | Done | In progress | Not started |
|---|---|---|---|
| product | | | |
| utils | | | |
| cashier | | | |
| manager | | | |
| assistant | | | |
| report | | | |

## Known limitations and future enhancements

- TODO for example: passwords stored as plain text, money stored as float,
  products that do not fit the arrays are skipped.


- **Product File Format:** Product names in `data/products.txt` **must not contain the `|` (pipe) character**, as `|` is used as the field delimiter in `sales_log/YYYYMMDD.txt`.
