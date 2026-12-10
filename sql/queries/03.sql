SELECT v.visited_on AS "Дата", p.name AS "Тариф",
       COALESCE(t.full_name, 'Самостоятельно') AS "Тренер"
FROM visits v
JOIN memberships m ON m.id = v.membership_id
JOIN clients c ON c.id = m.client_id
JOIN plans p ON p.id = m.plan_id
LEFT JOIN trainers t ON t.id = v.trainer_id
WHERE c.phone = $1
ORDER BY v.visited_on, v.id;
