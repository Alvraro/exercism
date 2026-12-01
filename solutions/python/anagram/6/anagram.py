"""find_anagrams"""
def find_anagrams(word: str, candidates: list):
    """find_anagrams"""
    lower_word = word.lower()
    sorted_word = sorted(lower_word)
    return [
        candidate for candidate in candidates
        if lower_word != candidate.lower()
            and len(word) == len(candidate)
            and sorted_word == sorted(candidate.lower())
    ]