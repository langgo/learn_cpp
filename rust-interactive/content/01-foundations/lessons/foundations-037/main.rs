fn main() {
    let dividend = -7i32;
    let divisor = 3i32;
    let quotient = dividend / divisor;
    let remainder = dividend % divisor;
    println!("q={quotient} r={remainder}");
    println!("rebuilt={}", quotient * divisor + remainder);
    println!("euclidean={}", dividend.rem_euclid(divisor));
}
