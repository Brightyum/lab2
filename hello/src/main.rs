fn add(a: i32, b: i32) -> i32 {
    a + b
}

fn main() {
    println!("Hello, world!");
    let a = 1;
    let b: i32 = 2;
    let c = add(a, b);
    println!("1 + 2 = {}", c);

    let mut q = 1;
    q = q + 1;
    println!("change x = {}", q);

    let tup: (i32, f64, u8) = (500, 6.4, 1);
    let (x,y,z) = tup;
    let first = tup.0;
    let second = tup.1;
    println!("x is {}, y is {}", first, y);

    let s = String::from("hello");
    take_ownership(s);

}

fn take_ownership(str: String) {
    println!("{}",str);
}
