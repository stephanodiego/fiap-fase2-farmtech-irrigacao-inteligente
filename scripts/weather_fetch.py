import json
from datetime import datetime

# Substitua pela resposta real da API OpenWeather (One Call / Forecast) se desejar
data = {
  "hourly": [
    {"dt": 1739557200, "pop": 0.6},
    {"dt": 1739560800, "pop": 0.2},
    {"dt": 1739564400, "pop": 0.1}
  ]
}

rainSoon = any(h.get("pop", 0) >= 0.5 for h in data.get("hourly", [])[:3])
print(json.dumps({"rainSoon": rainSoon, "checkedAtUTC": datetime.utcnow().isoformat()}))
