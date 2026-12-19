fn stop() -> ! {
    panic!("stop requested");
}

fn main() {
    let fail = std::hint::black_box(false);
    if fail { stop(); }
    println!("ready");
}
