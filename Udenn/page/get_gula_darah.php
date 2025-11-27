<?php
require 'config/database.php';
$query_latest_value = "SELECT value AS gula_darah, status FROM nilai ORDER BY id DESC LIMIT 1";
$result = mysqli_query($conn, $query_latest_value);

if ($result && mysqli_num_rows($result) > 0) {
    $row = mysqli_fetch_assoc($result);
    $gula_darah = $row['gula_darah'];
    $status = $row['status'];
} else {
    // Default nilai jika tidak ada data
    $gula_darah = '-';
    $status = 'x';
}
?>
