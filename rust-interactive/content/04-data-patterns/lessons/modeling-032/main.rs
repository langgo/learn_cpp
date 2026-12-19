enum Reading {
    Value(i32),
    Missing,
}

fn show(reading: Reading) {
    if let Reading::Value(number) = reading {
        println!("{}", number);
    }
}

fn main() {
    let pair = (2, 5);
    let (left, right) = pair;
    println!("{}", left + right);
    show(Reading::Value(9));
    show(Reading::Missing);
}
