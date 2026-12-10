CREATE TABLE clients (
    id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    full_name text NOT NULL CHECK (length(trim(full_name)) BETWEEN 2 AND 120),
    phone varchar(11) NOT NULL UNIQUE CHECK (phone ~ '^[0-9]{11}$')
);

CREATE TABLE plans (
    id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    name text NOT NULL UNIQUE CHECK (length(trim(name)) > 0),
    duration_days integer NOT NULL CHECK (duration_days BETWEEN 1 AND 366),
    price numeric(10,2) NOT NULL CHECK (price > 0)
);

CREATE TABLE memberships (
    id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    client_id integer NOT NULL REFERENCES clients(id) ON DELETE RESTRICT,
    plan_id integer NOT NULL REFERENCES plans(id) ON DELETE RESTRICT,
    starts_on date NOT NULL,
    ends_on date NOT NULL,
    sale_price numeric(10,2) NOT NULL CHECK (sale_price > 0),
    CHECK (ends_on >= starts_on)
);

CREATE TABLE trainers (
    id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    full_name text NOT NULL CHECK (length(trim(full_name)) BETWEEN 2 AND 120),
    specialty text NOT NULL CHECK (length(trim(specialty)) > 0)
);

CREATE TABLE visits (
    id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    membership_id integer NOT NULL REFERENCES memberships(id) ON DELETE RESTRICT,
    trainer_id integer REFERENCES trainers(id) ON DELETE RESTRICT,
    visited_on date NOT NULL,
    UNIQUE (membership_id, visited_on)
);

CREATE TABLE payments (
    id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    membership_id integer NOT NULL UNIQUE REFERENCES memberships(id) ON DELETE RESTRICT,
    amount numeric(10,2) NOT NULL CHECK (amount > 0),
    paid_on date NOT NULL,
    method text NOT NULL CHECK (method IN ('cash', 'card'))
);
