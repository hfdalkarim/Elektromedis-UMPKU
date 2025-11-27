<?php
// Ambil semua folder, kecuali Asset dan Cgi-bin (tidak case-sensitive)
$folders = array_filter(glob('*'), function ($folder) {
    return is_dir($folder) && !in_array(strtolower($folder), ['asset', 'cgi-bin']);
});
?>

<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <title>Elektromedis Server</title>
    <link href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.3/dist/css/bootstrap.min.css" rel="stylesheet">
    <style>
        body {
            background: linear-gradient(to right, #e3f2fd, #f8f9fa);
            font-family: 'Segoe UI', sans-serif;
        }
        .folder-card {
            transition: transform 0.2s ease-in-out, box-shadow 0.2s ease-in-out;
            border: none;
            border-radius: 1rem;
        }
        .folder-card:hover {
            transform: scale(1.05);
            box-shadow: 0 8px 20px rgba(0,0,0,0.1);
        }
        .folder-icon {
            font-size: 48px;
            color: #0d6efd;
        }
        .card-title {
            font-weight: 500;
            color: #333;
        }
    </style>
</head>
<body>
    <div class="container py-5">
        <h1 class="mb-3 text-center text-primary">🚀 SERVER ELEKTROMEDIS<br><small class="fs-5 text-muted">UMPKU Surakarta</small></h1>
        <p class="text-center text-muted mb-5">Pilih folder website untuk mengakses isinya:</p>

        <div class="row g-4 justify-content-center">
            <?php foreach ($folders as $folder): ?>
                <div class="col-12 col-sm-6 col-md-4 col-lg-3">
                    <a href="<?= htmlspecialchars($folder) ?>" class="text-decoration-none">
                        <div class="card folder-card shadow-sm text-center p-4">
                            <div class="folder-icon mb-2">📁</div>
                            <h5 class="card-title"><?= htmlspecialchars(ucfirst($folder)) ?></h5>
                        </div>
                    </a>
                </div>
            <?php endforeach; ?>
        </div>
    </div>
</body>
</html>
