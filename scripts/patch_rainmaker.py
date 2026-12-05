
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

# Add non-sensitive assisted-claim diagnostics. Never print claim payloads,
# PoP values, CSR contents, keys, certificates, or device identifiers.
claim_source = Path(
    "managed_components/espressif__esp_rainmaker/"
    "src/core/esp_rmaker_claim.c"
)

if not claim_source.exists():
    raise SystemExit(f"RainMaker claim source not found: {claim_source}")

claim = claim_source.read_text(encoding="utf-8")

def replace_once(text, old, new, label):
    count = text.count(old)
    if count == 0:
        if new in text:
            print(f"{label} already applied.")
            return text
        raise SystemExit(f"Could not locate RainMaker patch anchor: {label}")
    if count != 1:
        raise SystemExit(f"Expected one patch anchor for {label}, found {count}")
    print(f"Applied diagnostic: {label}")
    return text.replace(old, new, 1)

claim = replace_once(
    claim,
    "    esp_rmaker_claim_generate_csr(claim_data, esp_rmaker_get_node_id());",
    "    ESP_LOGI(TAG, \"Assisted claim: CSR generation started.\");\n"
    "    esp_err_t csr_err = esp_rmaker_claim_generate_csr(claim_data, esp_rmaker_get_node_id());\n"
    "    ESP_LOGI(TAG, \"Assisted claim: CSR generation finished with status %d.\", (int)csr_err);",
    "CSR task result",
)

claim = replace_once(
    claim,
    '    ESP_LOGD(TAG, "Received claim command: %d", command->msg);',
    '    ESP_LOGD(TAG, "Received claim command: %d", command->msg);\n'
    '    ESP_LOGI(TAG, "Assisted claim: command %d received.", command->msg);',
    "claim command receipt",
)

claim = replace_once(
    claim,
    "    *outlen = rmaker_claim__rmaker_claim_payload__get_packed_size(&response);",
    '    ESP_LOGI(TAG, "Assisted claim: command %d response status %d.",\n'
    "             command->msg, (int)response.resppayload->status);\n"
    "    *outlen = rmaker_claim__rmaker_claim_payload__get_packed_size(&response);",
    "claim response status",
)

claim = replace_once(
    claim,
    '    if (json_parse_start(&jctx, claim_data->payload, strlen(claim_data->payload)) == 0) {\n        char node_id[64];\n        int ret = json_obj_get_string(&jctx, "node_id", node_id, sizeof(node_id));',
    '    int json_parse_status = json_parse_start(&jctx, claim_data->payload, strlen(claim_data->payload));\n'
    '    ESP_LOGI(TAG, "Assisted claim: init response JSON parse status %d, length %u.",\n'
    '             json_parse_status, (unsigned int)strlen(claim_data->payload));\n'
    '    if (json_parse_status == 0) {\n'
    '        char node_id[64];\n'
    '        int node_id_length = -1;\n        int node_id_length_status = json_obj_get_strlen(&jctx, "node_id", &node_id_length);\n        ESP_LOGI(TAG, "Assisted claim: node_id string query status %d, length %d.",\n                 node_id_length_status, node_id_length);\n        int ret = json_obj_get_string(&jctx, "node_id", node_id, sizeof(node_id));\n'
    '        ESP_LOGI(TAG, "Assisted claim: node_id field extraction status %d.", ret);',
    "claim-init response parser diagnostics",
)

claim_source.write_text(claim, encoding="utf-8")
