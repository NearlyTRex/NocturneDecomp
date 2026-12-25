# Suspect entries for the tests of what is done with them


def suspect(kind, match, **extra):
    return {"type": kind, "match": match, **extra}


def kinds(suspects):
    """(type, match) of each, and where it was resolved or introduced when it says."""
    return [(s["type"], s["match"]) + tuple(s[k] for k in ("resolution_source", "introduced_by") if k in s)
            for s in suspects]
