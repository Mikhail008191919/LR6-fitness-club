SELECT c.id, c.full_name AS "Клиент", COUNT(v.id) AS "Посещений"
FROM clients c
JOIN memberships m ON m.client_id = c.id
JOIN visits v ON v.membership_id = m.id
WHERE v.visited_on BETWEEN $1::date AND $2::date
GROUP BY c.id
HAVING COUNT(v.id) >= $3::integer
ORDER BY "Посещений" DESC, c.id;
