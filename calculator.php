<?php

function evaluateExpression($expr) {
    $expr = preg_replace('/\s+/', '', $expr);
    $expr = preg_replace_callback('/([\d.]+)\^([\d.]+)/', function($matches) {
        return 'pow(' . $matches[1] . ',' . $matches[2] . ')';
    }, $expr);
    $expr = str_ireplace('ln', 'log', $expr);
    $expr = preg_replace('/\blog\(/', 'log10(', $expr);

    if (preg_match('/[^0-9+\-*\/().,^a-z]/i', $expr)) {
        return "Error: Invalid characters in expression.";
    }

    foreach (['exec', 'system', 'passthru', 'shell_exec', 'eval'] as $func) {
        if (stripos($expr, $func) !== false) {
            return "Error: Unsafe function used.";
        }
    }

    try {
        $result = @eval("return {$expr};");
        if ($result === false || is_nan($result)) {
            return "Error: Math error.";
        }
        return $result;
    } catch (Throwable $e) {
        return "Error: Evaluation failed.";
    }
}

if ($_SERVER["REQUEST_METHOD"] == "POST") {
    $input = $_POST["expression"] ?? '';
    $output = evaluateExpression($input);
}
?>

<!DOCTYPE html>
<html>
<head>
    <title>Scientific Calculator</title>
    <style>
        body { font-family: Arial, sans-serif; background: #f0f0f0; padding: 30px; }
        .calculator {
            background: white;
            padding: 20px;
            max-width: 400px;
            margin: auto;
            border-radius: 8px;
            box-shadow: 0 0 10px #ccc;
        }
        input[type=text] {
            width: 100%;
            padding: 10px;
            font-size: 16px;
            margin-bottom: 10px;
        }
        input[type=submit] {
            padding: 10px 20px;
            font-size: 16px;
            background: #007BFF;
            border: none;
            color: white;
            border-radius: 4px;
            cursor: pointer;
        }
        .result {
            margin-top: 15px;
            font-size: 18px;
            color: #333;
        }
    </style>
</head>
<body>
    <div class="calculator">
        <h2>Scientific Calculator</h2>
        <form method="post">
            <input type="text" name="expression" placeholder="e.g. sin(0.5) + sqrt(9)" required value="<?= htmlspecialchars($_POST['expression'] ?? '') ?>">
            <input type="submit" value="Calculate">
        </form>
        <?php if (isset($output)): ?>
            <div class="result"><strong>Result:</strong> <?= $output ?></div>
        <?php endif; ?>
    </div>
</body>
</html>
