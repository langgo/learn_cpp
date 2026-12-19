fn main() {
    let values = [1, 2, 3, 4, 5];
    println!("windows:");
    for window in values.windows(2) {
        println!("{window:?}");
    }
    println!("chunks:");
    for chunk in values.chunks(2) {
        println!("{chunk:?}");
    }

    let exact = values.chunks_exact(2);
    let rest = exact.remainder();
    println!("exact:");
    for chunk in exact {
        println!("{chunk:?}");
    }
    println!("remainder={rest:?}");
}
