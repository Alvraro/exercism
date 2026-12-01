"""find_anagrams"""
def find_anagrams(word: str, candidates: list):
    """find_anagrams"""
    return [
        candidate for candidate in candidates
        if word.lower() != candidate.lower()
            and len(word) == len(candidate)
            and sorted(word.lower()) == sorted(candidate.lower())
    ]