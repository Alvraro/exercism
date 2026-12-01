"""find_anagrams"""
def find_anagrams(word: str, candidates: list):
    """find_anagrams"""
    anagrams = []
    lc_word = word.lower()
    sorted_word = list(lc_word)
    sorted_word.sort()
    for candidate in candidates:
        lc_candidate = candidate.lower()
        if lc_candidate == lc_word or len(lc_candidate) != len(lc_word):
            continue

        sorted_candidate = list(lc_candidate)
        sorted_candidate.sort()
           
        if sorted_word == sorted_candidate:
            anagrams.append(candidate)

    return anagrams