fn main() {
    let mut delays = [7, 2, 7, 1, 6, 7, 9];
    let (left, pivot, right) = delays.select_nth_unstable(4);
    let pivot = *pivot;
    let partition = left.iter().all(|&value| value <= pivot)
        && right.iter().all(|&value| value >= pivot);
    println!("nth={pivot} partition={partition}");
}
