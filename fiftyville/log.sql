-- Keep a log of any SQL queries you execute as you solve the mystery.

-- Gather more info in relation to the incident. Suspect was in the Bakery.
SELECT description
FROM crime_scene_reports
WHERE month = 7 AND day = 28 AND year = 2023 AND street = 'Humphrey Street';

-- Investigate witness reports to get information.
--| Sometime within ten minutes of the theft, I saw the thief get into a car in the bakery parking lot and drive away.
--If you have security footage from the bakery parking lot, you might want to look for cars that left the parking lot in that time frame.

--| I don't know the thief's name, but it was someone I recognized. Earlier this morning, before I arrived at Emma's bakery,
--I was walking by the ATM on Leggett Street and saw the thief there withdrawing some money.

--| As the thief was leaving the bakery, they called someone who talked to them for less than a minute. In the call,
--I heard the thief say that they were planning to take the earliest flight out of Fiftyville tomorrow. The thief then asked the person on the other
--end of the phone to purchase the flight ticket.

SELECT transcript
FROM interviews
WHERE month=7 AND day = 28;

-- Investigate security footage from the bakery parking lot.
-- Suspected license plates:| license_plate |
--+---------------+
--| 5P2BI95       |
--| 94KL13X       |
--| 6P58WS2       |
--| 4328GD8       |
--| G412CB7       |
--| L93JTIZ       |
--| 322W7JE       |
--| 0NTHK55       |
--
SELECT license_plate
FROM bakery_security_logs
WHERE day=28 AND month=7 AND hour=10 AND minute BETWEEN 15 AND 25;

--Investigate atm transactions for suspicious activity
--+----------------+--------+
--| account_number | amount |
--+----------------+--------+
--| 28500762       | 48     |
--| 28296815       | 20     |
--| 76054385       | 60     |
--| 49610011       | 50     |
--| 16153065       | 80     |
--| 25506511       | 20     |
--| 81061156       | 30     |
--| 26013199       | 35     |
--+----------------+--------+

SELECT account_number, amount
FROM atm_transactions
WHERE day=28 AND month=7 AND transaction_type = 'withdraw' AND atm_location = 'Leggett Street';

-- Find a suspicious phone call
--+----------------+
--|     caller     |
--+----------------+
--| (130) 555-0289 |
--| (499) 555-9472 |
--| (367) 555-5533 |
--| (499) 555-9472 |
--| (286) 555-6063 |
--| (770) 555-1861 |
--| (031) 555-6622 |
--| (826) 555-1652 |
--| (338) 555-6650 |
--+----------------+

SELECT caller
FROM phone_calls
WHERE year= 2023 AND month=7 AND day=28 AND duration<60;

-- The first departing flight is the suspects flight. FIND passport number.

SELECT passport_number
FROM passengers
WHERE flight_id=
(SELECT id
FROM flights
WHERE year = 2023 AND day = 29 AND month= 7 ORDER BY hour LIMIT 1);

-- The first departing flight is the suspects flight. FIND destination airport

SELECT city
FROM airports
WHERE id=
(SELECT destination_airport_id
FROM flights
WHere year = 2023 AND day = 29 AND month= 7 ORDER by hour LIMIT 1);

-- We know the suspicious plates, bank accounts and phone numbers. We might find the suspect using them.

SELECT DISTINCT(name), city
  FROM people
  JOIN bank_accounts
    ON people.id = bank_accounts.person_id
  JOIN bakery_security_logs
    ON bakery_security_logs.license_plate = people.license_plate
  JOIN phone_calls
    ON people.phone_number = phone_calls.caller
  JOIN atm_transactions
    ON atm_transactions.account_number = bank_accounts.account_number
  JOIN passengers
    ON passengers.passport_number = people.passport_number
  JOIN flights
    ON flights.id = passengers.flight_id
  JOIN airports
    ON airports.id = flights.destination_airport_id
 WHERE atm_transactions.day=28 AND atm_transactions.month=7 AND atm_transactions.transaction_type = 'withdraw' AND
 atm_transactions.atm_location = 'Leggett Street' AND phone_calls.year= 2023 AND phone_calls.month=7 AND phone_calls.day=28 AND phone_calls.duration<60
 AND bakery_security_logs.day=28 AND bakery_security_logs.month=7 AND bakery_security_logs.hour=10
 AND bakery_security_logs.minute BETWEEN 15 AND 25 AND people.passport_number IN
 (SELECT passport_number
 FROM passengers
 WHERE flight_id = (
  SELECT id
  FROM flights
  WHERE year = 2023 AND day = 29 AND month = 7
  ORDER BY hour LIMIT 1
 )
 );

 -- to find the accomplice the person who talked with bruce.
SELECT name
FROM people
WHERE phone_number=(

SELECT receiver
FROM phone_calls
WHERE year= 2023 AND month=7 AND day=28 AND duration<60 AND caller=
(
  SELECT phone_number
  FROM people
  WHERE name = 'Bruce'
));
