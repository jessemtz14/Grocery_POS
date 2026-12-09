CREATE TABLE IF NOT EXISTS sales (
    sale_id INTEGER PRIMARY KEY,
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    subtotal_cents INTEGER NOT NULL CHECK (subtotal_cents >= 0),
    tax_cents INTEGER NOT NULL CHECK (tax_cents >= 0),
    total_cents INTEGER NOT NULL CHECK (total_cents >= 0),
    cash_tendered_cents INTEGER NOT NULL CHECK (cash_tendered_cents >= 0),
    change_cents INTEGER NOT NULL CHECK (change_cents >= 0)
);

CREATE TABLE IF NOT EXISTS sale_items (
    item_id INTEGER PRIMARY KEY,
    sale_id INTEGER NOT NULL REFERENCES sales(sale_id),
    product_code TEXT NOT NULL,
    product_name TEXT NOT NULL,
    pricing_type TEXT NOT NULL CHECK (pricing_type IN ('UNIT', 'WEIGHTED')),
    quantity INTEGER NOT NULL CHECK (quantity >= 0),
    weight_millipounds INTEGER NOT NULL CHECK(weight_millipounds >= 0),
    unit_price_cents INTEGER NOT NULL CHECK (unit_price_cents >= 0),
    line_total_cents INTEGER NOT NULL CHECK (line_total_cents >= 0)
);

CREATE TABLE IF NOT EXISTS products (
    product_id INTEGER PRIMARY KEY,
    product_code TEXT NOT NULL UNIQUE,
    name TEXT NOT NULL,
    category TEXT NOT NULL,
    price_cents INTEGER NOT NULL CHECK (price_cents >= 0),
    pricing_type TEXT NOT NULL
        CHECK (pricing_type IN('UNIT', 'WEIGHTED')),
    active INTEGER NOT NULL DEFAULT 1 CHECK (active IN (0,1)),
    taxable INTEGER NOT NULL DEFAULT 0 CHECK (taxable IN (0, 1))
);

