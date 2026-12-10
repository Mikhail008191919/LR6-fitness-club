SELECT name AS "Тариф", price AS "Цена"
FROM plans
WHERE price > (SELECT AVG(price) FROM plans)
ORDER BY price DESC;
