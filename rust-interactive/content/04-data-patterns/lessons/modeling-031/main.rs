enum Input {
    Number(i32),
    Missing,
}

fn double(input: Input) {
    let Input::Number(value) = input else {
        println!("missing");
        return;
    };
    println!("{}", value * 2);
}

fn main() {
    double(Input::Number(4));
    double(Input::Missing);
}
