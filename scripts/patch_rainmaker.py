
from pathlib import Path
import re

source = Path(
    "managed_components/espressif__esp_rainmaker/"
    "src/core/esp_rmaker_node_auth.c"
)

if not source.exists():
    raise SystemExit(f"RainMaker source not found: {source}")

content = source.read_text(encoding="utf-8")

pattern = re.compile(
    r"(mbedtls_rsa_rsassa_pss_sign\s*\(\s*"
    r"rsa_ctx\s*,\s*myrand\s*,\s*NULL\s*,\s*)"
    r"MBEDTLS_MD_SHA256\s*,"
)

if re.search(
    r"mbedtls_rsa_rsassa_pss_sign\s*\(\s*"
    r"rsa_ctx\s*,\s*myrand\s*,\s*NULL\s*,\s*"
    r"MBEDTLS_RSA_PRIVATE\s*,",
    content,
):
    print("Compatibility patch already applied.")

elif pattern.search(content):
    content = pattern.sub(
        r"\1MBEDTLS_RSA_PRIVATE,\n"
        r"                                    MBEDTLS_MD_SHA256,",
        content,
        count=1,
    )
    source.write_text(content, encoding="utf-8")
    print("RainMaker RSA compatibility patch applied.")

else:
    raise SystemExit(
        "Expected RSA function call was not found. No changes made."
    )
