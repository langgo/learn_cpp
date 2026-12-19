fn main() {
    let arr = [10, 20, 30];
    let mut sum = 0;
    for x in &arr {
        sum += *x;
    }
    println!("ref_sum={sum}");

    let mut copied = 0;
    for &x in &arr {
        copied += x;
    }
    println!("copied_sum={copied}");

    let mut values = [1, 2, 3];
    for x in &mut values {
        *x *= 2;
    }
    println!("mutated={values:?}");

    for &mut x in &mut values {
        let doubled = x * 2;
        println!("copied_from_mut={doubled}");
    }
}
