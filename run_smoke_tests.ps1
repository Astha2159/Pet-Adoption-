# Smoke tests for Paw Paradise backend
# Run this from the backend folder in PowerShell

$log = "smoke_test_$(Get-Date -Format 'yyyyMMdd_HHmmss').log"
Write-Host "Running smoke tests, logging to $log"

function Run-Test($desc, $scriptblock) {
    Write-Host "== $desc =="
    "== $desc ==" | Out-File -FilePath $log -Append
    try {
        $res = & $scriptblock
        $json = $res | ConvertTo-Json -Depth 5
        Write-Host $json
        $json | Out-File -FilePath $log -Append
    } catch {
        $err = "ERROR: $($_.Exception.Message)"
        Write-Host $err
        $err | Out-File -FilePath $log -Append
    }
    Write-Host ""
}

# Base URL
$base = 'http://localhost:5500/api'

Run-Test 'GET /api/pets' { Invoke-RestMethod -Uri "$base/pets" -Method GET }
Run-Test 'POST /api/pets' { Invoke-RestMethod -Uri "$base/pets" -Method POST -Body '{"name":"Buddy","type":"Dog","breed":"Labrador","age_years":3,"age_months":0,"gender":"Male","location":"Shelter","image_url":"http://example.com/buddy.jpg"}' -ContentType 'application/json' }
Run-Test 'GET /api/pets (after create)' { Invoke-RestMethod -Uri "$base/pets" -Method GET }
Run-Test 'DELETE /api/pets/1' { Invoke-RestMethod -Uri "$base/pets/1" -Method DELETE }
Run-Test 'GET /api/pets (after delete)' { Invoke-RestMethod -Uri "$base/pets" -Method GET }

Run-Test 'POST /api/users/register' { Invoke-RestMethod -Uri "$base/users/register" -Method POST -Body '{"name":"TestUser","email":"test@example.com","password":"pass","phone":"555-0000","address":"1 Test St","residence_type":"House"}' -ContentType 'application/json' }
Run-Test 'POST /api/users/login' { Invoke-RestMethod -Uri "$base/users/login" -Method POST -Body '{"email":"test@example.com","password":"pass"}' -ContentType 'application/json' }
Run-Test 'POST /api/applications' { Invoke-RestMethod -Uri "$base/applications" -Method POST -Body '{"user_id":1,"pet_id":1,"user_name":"Alice","user_email":"alice@example.com","user_phone":"555-0000","user_address":"123 Lane","residence_type":"House","pet_ownership":1,"pet_care_plan":"I will care for the pet."}' -ContentType 'application/json' }

Write-Host "Smoke tests finished. Log: $log"
Write-Host "Open $log to review results."
