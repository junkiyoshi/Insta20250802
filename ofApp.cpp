#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

	ofSetFrameRate(25);
	ofSetWindowTitle("openframeworks");

	ofBackground(39);

	this->font_size = 40;
	ofTrueTypeFontSettings font_settings("fonts/msgothic.ttc", this->font_size);
	this->font.load(font_settings);

	this->words = {

		"1", "2", "3",
	};

	for (float y = (this->font_size * 1.2) * 12; y >= (this->font_size * 1.2) * -12; y -= this->font_size * 1.2) {

		for (float x = (this->font_size * 0.8) * -12; x <= (this->font_size * 0.8) * 12; x += this->font_size * 0.8) {

			this->location_list.push_back(glm::vec2(x, y));
			this->index_list.push_back((int)ofRandom(this->words.size()));
			this->param_list.push_back(true);
		}
	}
}

//--------------------------------------------------------------
void ofApp::update() {

	for (auto& param : this->param_list) {

		param = false;
	}

	for (int i = 0; i < this->location_list.size(); i++) {

		auto y = ((int)((this->location_list[i].x + 1000) * 10 + ofGetFrameNum() * 10) % 1200) - 600;

		if (this->location_list[i].y > y - 60 && this->location_list[i].y < y + 60) {

			this->index_list[i] += ofRandom(1, 5);

			this->index_list[i] = (int)this->index_list[i] % this->words.size();
			this->param_list[i] = true;
		}
	}
}

//--------------------------------------------------------------
void ofApp::draw() {

	this->cam.begin();
	
	for (int i = 0; i < this->location_list.size(); i++) {

		ofColor color;
		color.setHsb(128, 230, 255);

		ofPushMatrix();
		ofTranslate(this->location_list[i]);

		auto flag_1 = false;
		auto flag_2 = false;

		if (this->param_list[i]) {

			ofRotateY(ofMap(ofNoise(this->location_list[i].y * 0.005, ofGetFrameNum() * 0.03), 0, 1, -3600, 3600));
		}

		if (i < this->location_list.size() - this->words.size() - 50 &&
			this->index_list[i] == 0 &&
			this->index_list[i + 25] == 1 &&
			this->index_list[i + 50] == 2) {
		}
		else if (i > 25 &&
			i < this->location_list.size() - this->words.size() - 25 &&
			this->index_list[i - 25] == 0 &&
			this->index_list[i] == 1 &&
			this->index_list[i + 25] == 2) {
		}
		else if (i > 50 &&
			i < this->location_list.size() - this->words.size() &&
			this->index_list[i - 50] == 0 &&
			this->index_list[i - 25] == 1 &&
			this->index_list[i] == 2) {
		}
		else {

			flag_1 = true;
		}

		if (i < this->location_list.size() - this->words.size() &&
			this->index_list[i] == 0 &&
			this->index_list[i + 1] == 1 &&
			this->index_list[i + 2] == 2) {
		}
		else if (i > 1 &&
			i < this->location_list.size() - this->words.size() &&
			this->index_list[i - 1] == 0 &&
			this->index_list[i] == 1 &&
			this->index_list[i + 1] == 2) {
		}
		else if (i > 2 &&
			i < this->location_list.size() - this->words.size() &&
			this->index_list[i - 2] == 0 &&
			this->index_list[i - 1] == 1 &&
			this->index_list[i] == 2) {
		}
		else {

			flag_2 = true;
		}

		flag_1&& flag_2 ? ofSetColor(0) : ofSetColor(color);

		this->font.drawString(this->words[this->index_list[i]], this->font_size * -0.25, this->font_size * -0.5);

		ofPopMatrix();
	}

	this->cam.end();

	/*
	int start = 500;
	if (ofGetFrameNum() > start) {

		ostringstream os;
		os << setw(4) << setfill('0') << ofGetFrameNum() - start;
		ofImage image;
		image.grabScreen(0, 0, ofGetWidth(), ofGetHeight());
		image.saveImage("image/cap/img_" + os.str() + ".jpg");
		if (ofGetFrameNum() - start >= 25 * 20) {

			std::exit(1);
		}
	}
	*/
}

//--------------------------------------------------------------
int main() {

	ofSetupOpenGL(720, 720, OF_WINDOW);
	ofRunApp(new ofApp());
}