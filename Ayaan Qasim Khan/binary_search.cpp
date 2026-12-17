int binarySearch(Book a[], int lo, int hi, int id) {
    if (lo > hi) return -1;
    int mid = (lo + hi) / 2;
    if (a[mid].id == id) return mid;
    if (a[mid].id < id) return binarySearch(a, mid + 1, hi, id);
    return binarySearch(a, lo, mid - 1, id);
}
