SELECT p.name AS "Тариф", COUNT(m.id) AS "Оформлено",
       COUNT(pay.id) AS "Оплачено",
       COALESCE(SUM(pay.amount), 0)::numeric(12,2) AS "Выручка"
FROM plans p
LEFT JOIN memberships m ON m.plan_id = p.id
LEFT JOIN payments pay ON pay.membership_id = m.id
GROUP BY p.id
ORDER BY p.id;
