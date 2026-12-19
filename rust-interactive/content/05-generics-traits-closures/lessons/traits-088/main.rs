fn call_int<F: FnOnce(i32) -> i32>(f: F) -> i32 {
    f(5)
}

fn call_text<F: FnOnce() -> String>(f: F) -> String {
    f()
}

fn main() {
    let base = 10;
    let add = move |x| x + base;
    println!("first={} second={}", call_int(add), call_int(add));

    let name = String::from("hi");
    let greet = move || name.clone();
    let copy = greet.clone();
    println!("one={} two={}", call_text(greet), call_text(copy));
}
