SELECT paid_on AS "Дата", COUNT(*) AS "Платежей",
       SUM(amount) AS "Выручка"
FROM payments
WHERE paid_on BETWEEN $1::date AND $2::date
GROUP BY paid_on
ORDER BY paid_on;
