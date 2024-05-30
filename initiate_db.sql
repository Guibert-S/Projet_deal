-- Create database in PostgreSQL (note: in PostgreSQL, we do not set character set and collation at the database level)
--
-- Table structure for table `deals`
--

-- Create the 'banks' table to store bank information
CREATE TABLE banks (
                       bank_id SERIAL PRIMARY KEY,
                       name VARCHAR(255) NOT NULL
);

-- Create the 'borrowers' table to store borrower information
CREATE TABLE borrowers (
                           borrower_id SERIAL PRIMARY KEY,
                           name VARCHAR(255) NOT NULL
);

-- Create the 'deals' table to manage financing contract information
CREATE TABLE deals (
                       deal_id SERIAL PRIMARY KEY,
                       contract_number VARCHAR(255) NOT NULL,
                       agent_id INT NOT NULL,
                       borrower_id INT NOT NULL,
                       project_amount DECIMAL(15, 2) NOT NULL,
                       currency VARCHAR(10) NOT NULL,
                       start_date DATE NOT NULL,
                       end_date DATE,
                       status VARCHAR(50),
                       FOREIGN KEY (agent_id) REFERENCES banks(bank_id),
                       FOREIGN KEY (borrower_id) REFERENCES borrowers(borrower_id)
);

-- Create the 'facilities' table to store financing tranche information
CREATE TABLE facilities (
                            facility_id SERIAL PRIMARY KEY,
                            deal_id INT NOT NULL,
                            start_date DATE NOT NULL,
                            end_date DATE,
                            amount DECIMAL(15, 2) NOT NULL,
                            currency VARCHAR(10) NOT NULL,
                            interest_rate DECIMAL(10, 2) NOT NULL,
                            FOREIGN KEY (deal_id) REFERENCES deals(deal_id)
);

-- Create the 'lenders' table to link lenders to banks
CREATE TABLE lenders (
                         lender_id SERIAL PRIMARY KEY,
                         bank_id INT NOT NULL,
                         FOREIGN KEY (bank_id) REFERENCES banks(bank_id)
);

-- Create the 'facility_lenders' table to manage the relationship between facilities and lenders
CREATE TABLE facility_lenders (
                                  facility_id INT NOT NULL,
                                  lender_id INT NOT NULL,
                                  PRIMARY KEY (facility_id, lender_id),
                                  FOREIGN KEY (facility_id) REFERENCES facilities(facility_id),
                                  FOREIGN KEY (lender_id) REFERENCES lenders(lender_id)
);

-- Create the 'parts' table to track repayments made by borrowers on tranches
CREATE TABLE parts (
                       part_id SERIAL PRIMARY KEY,
                       facility_id INT NOT NULL,
                       amount_repaid DECIMAL(15, 2) NOT NULL,
                       repayment_date DATE,
                       FOREIGN KEY (facility_id) REFERENCES facilities(facility_id)
);

-- Create the 'portfolios' table to manage borrower or lender portfolios
CREATE TABLE portfolios (
                            portfolio_id SERIAL PRIMARY KEY,
                            owner_id INT NOT NULL,
                            description TEXT
    );

-- Create the 'portfolio_positions' table to track the different parts and interests accumulated in portfolios
CREATE TABLE portfolio_positions (
                                   entry_id SERIAL PRIMARY KEY,
                                   portfolio_id INT NOT NULL,
                                   part_id INT NOT NULL,
                                   date_recorded DATE NOT NULL,
                                   FOREIGN KEY (portfolio_id) REFERENCES portfolios(portfolio_id),
                                   FOREIGN KEY (part_id) REFERENCES parts(part_id)
);

--
-- Data insertion part
--

-- Inserting data into the 'banks' table
INSERT INTO banks (name) VALUES
                             ('BNP Paribas'),
                             ('Société Générale'),
                             ('HSBC');

-- Inserting data into the 'borrowers' table
INSERT INTO borrowers (name) VALUES
                                 ('Air France'),
                                 ('British Airways');

-- Inserting data into the 'deals' table
INSERT INTO deals (contract_number, agent_id, borrower_id, project_amount, currency, start_date, end_date, status) VALUES
                                                                                                                       ('S1234', 1, 1, 200000000.00, 'EUR', '2024-01-01', '2029-01-01', 'active'),
                                                                                                                       ('Z5678', 2, 2, 150000000.00, 'GBP', '2024-02-15', '2030-02-15', 'active');

-- Inserting data into the 'facilities' table
INSERT INTO facilities (deal_id, start_date, end_date, amount, currency, interest_rate) VALUES
                                                                             (1, '2024-01-01', '2024-12-31', 100000000.00, 'EUR', 0.05),
                                                                             (1, '2025-01-01', '2025-12-31', 100000000.00, 'EUR', 0.10),
                                                                             (2, '2024-02-15', '2025-02-14', 75000000.00, 'GBP', 0.07),
                                                                             (2, '2025-02-15', '2026-02-14', 75000000.00, 'GBP', 0.09);

-- Inserting data into the 'lenders' table
INSERT INTO lenders (bank_id) VALUES
                                  (1),
                                  (2),
                                  (3);

-- Inserting data into the 'facility_lenders' table
INSERT INTO facility_lenders (facility_id, lender_id) VALUES
                                                          (1, 1),
                                                          (1, 2),
                                                          (2, 3),
                                                          (3, 1),
                                                          (3, 2),
                                                          (4, 3);

-- Inserting data into the 'parts' table
INSERT INTO parts (part_id,facility_id, amount_repaid ) VALUES
                                                                   (1,1, 0.0),
                                                                   (2,2, 0.0),
                                                                   (3,3, 0.0),
                                                                   (4,4, 0.0);

-- Inserting data into the 'portfolios' table
INSERT INTO portfolios (owner_id, description) VALUES
                                                   (1, 'Portfolio for BNP Paribas'),
                                                   (2, 'Portfolio for Société Générale'),
                                                   (3, 'Portfolio for HSBC');

-- Inserting data into the 'portfolio_positions' table
INSERT INTO portfolio_positions (portfolio_id, part_id, date_recorded) VALUES
                                                                                          (1, 1, '2024-06-01'),
                                                                                          (1, 2, '2024-07-01'),
                                                                                          (2, 3, '2025-01-01'),
                                                                                          (3, 4, '2024-08-15');
