fn main() {
    let ready = true;
    let blocked = false;
    println!("negated={}", !ready);
    println!("grouped={}", !(ready && blocked));
}
