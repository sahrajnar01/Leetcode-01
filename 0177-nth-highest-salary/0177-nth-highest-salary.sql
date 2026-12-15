CREATE FUNCTION getNthHighestSalary(N INT) RETURNS INT
BEGIN

    IF N<=0 THEN
        RETURN NULL;
    END IF ;

    SET N=N-1;

    RETURN (
        SELECT DISTINCT salary FROM Employee order by salary desc limit 1 offset N
    );
END

-- CREATE FUNCTION getNthHighestSalary(N INT) RETURNS INT
-- BEGIN
--   DECLARE total_distinct INT;
--   DECLARE off_val INT;

--   -- 1. Store the distinct salary count into a variable
--   SELECT COUNT(DISTINCT salary) INTO total_distinct FROM Employee;

--   -- 2. Check edge cases with IF-ELSE
--   IF N <= 0 OR total_distinct < N THEN
--     RETURN NULL;
--   ELSE
--     SET off_val = N - 1;
--     RETURN (
--       SELECT DISTINCT salary
--       FROM Employee
--       ORDER BY salary DESC
--       LIMIT 1 OFFSET off_val
--     );
--   END IF;
-- END