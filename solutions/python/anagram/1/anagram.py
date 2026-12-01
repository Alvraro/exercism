def find_anagrams(word, candidates):
    anagrams = []
    lc_word = word.lower()
    sorted_word = [l for l in lc_word]
    sorted_word.sort()
    for candidate in candidates:
        lc_candidate = candidate.lower()
        if lc_candidate == lc_word or len(lc_candidate) != len(lc_word):
            continue

        sorted_candidate = [l for l in lc_candidate]
        sorted_candidate.sort()
           
        if(sorted_word == sorted_candidate):
            anagrams.append(candidate)

    return anagrams