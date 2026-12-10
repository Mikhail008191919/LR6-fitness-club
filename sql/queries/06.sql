SELECT t.id, t.full_name AS "Тренер", COUNT(v.id) AS "Посещений",
       COUNT(DISTINCT m.client_id) AS "Клиентов"
FROM trainers t
LEFT JOIN visits v ON v.trainer_id = t.id
LEFT JOIN memberships m ON m.id = v.membership_id
GROUP BY t.id
ORDER BY "Посещений" DESC, t.id;
