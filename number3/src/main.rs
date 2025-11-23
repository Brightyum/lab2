use std::collections::HashMap;

fn main() {
    let mut phoneBook : HashMap<String, String> = HashMap::new();

    loop {
        println!("이름을 입력하세요");
        let mut name = String::new();
        std::io::stdin().read_line(&mut name).expect("입력 실패");
        println!("전화번호를 입력하세요");
        let mut phoneNumber = String::new();
        std::io::stdin().read_line(&mut phoneNumber).expect("입력 실패");

        phoneBook.insert(name.trim().to_string(), phoneNumber.trim().to_string());
        println!("현재 전화번호부: {:?}", phoneBook);
        println!("계속 추가하시겠습니까? (y/n)");
        let mut answer = String::new();
        std::io::stdin().read_line(&mut answer).expect("입력 실패");
        if answer.trim().to_lowercase() != "y" {
            break;
        }
    }
}
