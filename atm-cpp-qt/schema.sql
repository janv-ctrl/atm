-- Database schema for kunaltyagi9/ATM-Simulator-System
-- Reverse-engineered from the exact SQL queries used in the Java source
-- (Conn.java connects to jdbc:mysql:///bankmanagementsystem as root/root)

CREATE DATABASE IF NOT EXISTS bankmanagementsystem;
USE bankmanagementsystem;

-- Signup.java  -> Page 1 of the signup wizard
CREATE TABLE signup (
    formno   VARCHAR(20)  PRIMARY KEY,
    name     VARCHAR(100),
    fname    VARCHAR(100),
    dob      VARCHAR(20),
    gender   VARCHAR(10),
    email    VARCHAR(100),
    marital  VARCHAR(20),
    address  VARCHAR(255),
    city     VARCHAR(50),
    pincode  VARCHAR(10),
    state    VARCHAR(50)
);

-- Signup2.java -> Page 2 of the signup wizard
CREATE TABLE signup2 (
    formno     VARCHAR(20) PRIMARY KEY,
    religion   VARCHAR(50),
    category   VARCHAR(50),
    income     VARCHAR(50),
    education  VARCHAR(50),
    occupation VARCHAR(50),
    pan        VARCHAR(20),
    aadhar     VARCHAR(20),
    scitizen   VARCHAR(10),
    eaccount   VARCHAR(10)
);

-- Signup3.java -> Page 3: card/account creation (also writes to `login`)
CREATE TABLE signup3 (
    formno   VARCHAR(20) PRIMARY KEY,
    atype    VARCHAR(50),
    cardno   VARCHAR(20),
    pin      VARCHAR(10),
    facility VARCHAR(50)
);

-- Login.java / used for authentication
CREATE TABLE login (
    formno VARCHAR(20) PRIMARY KEY,
    cardno VARCHAR(20),
    pin    VARCHAR(10)
);

-- Deposit.java / Withdrawl.java / FastCash.java / MiniStatement.java / BalanceEquiry.java
CREATE TABLE bank (
    pin      VARCHAR(10),
    date     VARCHAR(30),
    type     VARCHAR(20),
    amount   VARCHAR(20)
);
