SELECT c.id, c.full_name AS "Клиент", COUNT(v.id) AS "Посещений"
FROM clients c
LEFT JOIN memberships m ON m.client_id = c.id
LEFT JOIN visits v ON v.membership_id = m.id
GROUP BY c.id
ORDER BY "Посещений" DESC, c.id;
