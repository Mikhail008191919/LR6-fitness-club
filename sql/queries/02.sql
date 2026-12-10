SELECT m.id, c.full_name AS "Клиент", p.name AS "Тариф",
       m.ends_on AS "Действует до"
FROM memberships m
JOIN clients c ON c.id = m.client_id
JOIN plans p ON p.id = m.plan_id
JOIN payments pay ON pay.membership_id = m.id
WHERE $1::date BETWEEN m.starts_on AND m.ends_on
  AND pay.paid_on <= $1::date
ORDER BY m.id;
