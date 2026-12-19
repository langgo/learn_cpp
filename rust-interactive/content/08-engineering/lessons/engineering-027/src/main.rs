macro_rules! label {
    () => { "standard" };
}

fn main() {
    println!("{}", lesson::answer!());
    {
        println!("before={}", label!());
        macro_rules! label {
            () => { "section" };
        }
        println!("inside={}", label!());
        macro_rules! label {
            () => { "updated" };
        }
        println!("after={}", label!());
    }
    println!("outside={}", label!());
}
