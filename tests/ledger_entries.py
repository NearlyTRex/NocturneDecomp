# Entries of the verified signature ledger, for the tests that read one


def entry(**overrides):
    base = {"program": "dst.exe", "address": "00500010", "name": "core_a.cpp_CBox_grow_FUN_00500010",
            "ret": "void", "conv": "__cdecl", "params": [{"name": "this_ptr", "type": "CBox *"}],
            "expect": {"name": "core_a.cpp_FUN_00500010", "range": ["00500010", "00500010"]},
            "basis": "sibling",
            "source": {"program": "src.exe", "address": "00400010", "name": "x", "note": "same body",
                       "confidence": "high"}}
    base.update(overrides)
    return base
