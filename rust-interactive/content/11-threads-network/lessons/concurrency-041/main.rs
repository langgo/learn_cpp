use std::cell::Cell;

thread_local! {
    static COUNT: Cell<u32> = const { Cell::new(0) };
    static TEXT: String = String::from("cache");
}

fn bump() -> u32 {
    COUNT.with(|count| {
        let next = count.get() + 1;
        count.set(next);
        next
    })
}

fn main() {
    println!("main first={}", bump());
    let worker = std::thread::spawn(|| (bump(), bump())).join().unwrap();
    println!("worker={worker:?}");
    println!("main next={}", bump());
    let label = TEXT.with(|text| text.clone());
    println!("label={label}");
}
