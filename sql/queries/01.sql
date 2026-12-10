SELECT m.id, c.full_name AS "Клиент", p.name AS "Тариф",
       m.starts_on AS "Начало", m.ends_on AS "Конец",
       m.sale_price AS "Цена"
FROM memberships m
INNER JOIN clients c ON c.id = m.client_id
INNER JOIN plans p ON p.id = m.plan_id
ORDER BY m.id;
