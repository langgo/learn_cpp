fn main() {
    let left = false;
    let result = left && {
        println!("right evaluated");
        true
    };
    println!("result={result}");
}
