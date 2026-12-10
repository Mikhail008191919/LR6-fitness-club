SELECT m.id, c.full_name AS "Клиент", p.name AS "Тариф",
       m.sale_price AS "К оплате"
FROM memberships m
JOIN clients c ON c.id = m.client_id
JOIN plans p ON p.id = m.plan_id
LEFT JOIN payments pay ON pay.membership_id = m.id
WHERE pay.id IS NULL
ORDER BY m.id;
